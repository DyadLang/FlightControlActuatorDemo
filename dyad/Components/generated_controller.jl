# The outer controller as C: generated from the Dyad component OuterController, compiled,
# and run on the controller's clock inside the same actuator model.
#
#   OuterController.dyad     --generate_controller_code-->  c/actuator_controller.c
#   c/actuator_controller.c  --compile_controller_code-->   shared library
#   shared library           --GeneratedOuterController-->  the actuator model

using ModelingToolkit: ModelingToolkit, System, Equation, ShiftIndex, t_nounits,
    @variables, @parameters, @register_symbolic
using SciMLBase: Clock
using Libdl: Libdl
using SynchToolkit: SynchToolkit

const CONTROLLER_CODE = normpath(@__DIR__, "..", "..", "c")
const CONTROLLER_PERIOD = 2.5e-4
const CONTROLLER_INPUTS = (:x_ref, :x, :w, :v_dc)
const CONTROLLER_OUTPUTS = (:i_d_ref, :i_q_ref)
const CONTROLLER_SETTINGS = (
    :field_weakening,
    :w_weakening,
    :w_pos,
    :w_speed,
    :v_max,
    :i_max,
    :k_screw,
    :J_total,
    :p,
    :Rs,
    :Ls,
    :psi_m,
    :m_max,
)

# The compiled node lives in a newer world than this code
_in_node_world(f, node, args...; kw...) =
    Base.invoke_in_world(node.world, f, args...; kw...)

"""
    controller_node()

Compile `OuterController` to one step function, on one clock with the period `CONTROLLER_PERIOD`.
"""
function controller_node()
    controller = ModelingToolkit.toggle_namespacing(
        OuterController(name = :actuator_controller),
        false,
    )
    clock = Clock(CONTROLLER_PERIOD)
    # Naming the clock of one input is enough; the compiler infers the rest.
    inputs = Any[
        SynchToolkit.ClockedInput(
            getproperty(controller, s); name = s,
            clock = s === :x_ref ? clock : nothing
        ) for s in CONTROLLER_INPUTS
    ]
    push!(
        inputs, SynchToolkit.InputClock(clock),
        SynchToolkit.ParametersStruct(arg_name = :config, struct_name = :Config)
    )
    outputs = [
        SynchToolkit.ClockedOutput(getproperty(controller, s); name = s) for
            s in CONTROLLER_OUTPUTS
    ]
    return SynchToolkit.stkcompile(controller; inputs, outputs)
end

"""
    generate_controller_code(dir = CONTROLLER_CODE)

Write `OuterController` as C to `dir`: the step function, its header, and
`actuator_controller_config.c` with the default parameters. Run it in a fresh Julia process
through `scripts/generate_c.jl`; the order of terms can depend on earlier work in a session.
"""
function generate_controller_code(dir = CONTROLLER_CODE)
    mkpath(dir)
    node = controller_node()
    _in_node_world(
        SynchToolkit.SynchJulia.export_c, node, dir, SynchToolkit.node(node),
        node.input_types; name = "actuator_controller"
    )
    rm(joinpath(dir, "actuator_controller.pc"); force = true)
    for file in ("actuator_controller.c", "actuator_controller.h")
        # Leave out names that belong to this session or computer
        path = joinpath(dir, file)
        text = replace(
            read(path, String), r"var\"##SynchRuntime#\d+\"" => "SynchRuntime",
            r"(at|in|from) /\S*/packages/" => s"\1 ",
            normpath(@__DIR__, "..", "..") => ""
        )
        occursin(homedir(), text) &&
            error("the generated C still contains a path on this computer")
        write(path, text)
    end
    Config = last(node.input_types.parameters)
    config = _in_node_world(Config, node)
    # The exporter changes some names
    c_name = SynchToolkit.SynchJulia.mangle_ident
    fields = [
        "    .$(c_name(f)) = $(getfield(config, f)),"
            for f in fieldnames(Config)
    ]
    setters = [
        "    config->$(c_name(s)) = settings[$(i - 1)]$(s === :field_weakening ? " > 0.5" : "");"
            for (i, s) in enumerate(CONTROLLER_SETTINGS)
    ]
    write(
        joinpath(dir, "actuator_controller_config.c"),
        """
        /* Default parameters of the Dyad component OuterController. They are not the settings of
         * the recommended design, which has field_weakening = true and psi_m = 1.03 * 0.0149.
         * The actuator model sets these with actuator_controller_configure. Do the same in a drive. */
        #include "actuator_controller.h"

        Config actuator_controller_config(void) {
            Config config = {
        $(join("    " .* fields, "\n"))
            };
            return config;
        }

        /* Sets every value that the actuator model passes. The order is that of
         * CONTROLLER_SETTINGS in dyad/Components/generated_controller.jl. */
        void actuator_controller_configure(Config *config, const double *settings) {
            *config = actuator_controller_config();
        $(join(setters, "\n"))
        }

        size_t actuator_controller_config_size(void) { return sizeof(Config); }
        """,
    )
    return dir
end

"""
    compile_controller_code(dir = CONTROLLER_CODE)

Compile the generated C with the system C compiler (or `CC`) and return the path of the
shared library. Contraction and fast math are off so that it rounds as the Dyad model does.
"""
function compile_controller_code(dir = CONTROLLER_CODE)
    compiler = Cmd(String.(split(get(ENV, "CC", "cc"))))
    isnothing(Sys.which(first(compiler))) &&
        error("no C compiler found; install one or set CC")
    library = joinpath(mktempdir(), "actuator_controller.$(Libdl.dlext)")
    sources = joinpath.(dir, ["actuator_controller.c", "actuator_controller_config.c"])
    pic = Sys.iswindows() ? `` : `-fPIC`
    flags = `-std=c11 -O2 -ffp-contract=off -fno-fast-math -shared $pic -I$dir`
    run(`$compiler $flags $sources -o $library -lm`)
    return library
end

const _CONTROLLER_LIBRARY = Ref("")
const _CONTROLLER_LOCK = ReentrantLock()

"""
    controller_library()

Return the compiled controller. It is built the first time it is needed in a session.
"""
controller_library() = lock(_CONTROLLER_LOCK) do
    isfile(_CONTROLLER_LIBRARY[]) || (_CONTROLLER_LIBRARY[] = compile_controller_code())
    return _CONTROLLER_LIBRARY[]
end

"""
    ControllerSession()

Hold one running copy of the C controller: its parameters, memory and latest outputs.
"""
mutable struct ControllerSession
    step::Ptr{Cvoid}
    config::Vector{UInt64}
    memory::Vector{UInt64}
    i_d_ref::Base.RefValue{Float64}
    i_q_ref::Base.RefValue{Float64}
end
ControllerSession() = ControllerSession(C_NULL, UInt64[], UInt64[], Ref(0.0), Ref(0.0))

"""
    begin_controller!(s, settings, library = controller_library())

Load the C and return it to its power-on state, so that a model can be solved again.
"""
begin_controller!(s::ControllerSession, settings::AbstractVector) =
    begin_controller!(s, settings, controller_library())
function begin_controller!(s::ControllerSession, settings::AbstractVector, library)
    length(settings) == length(CONTROLLER_SETTINGS) ||
        error("expected $(length(CONTROLLER_SETTINGS)) settings")
    lib = Libdl.dlopen(library)
    s.memory = zeros(
        UInt64,
        cld(
            unsafe_load(Ptr{Csize_t}(Libdl.dlsym(lib, :actuator_controller_state_size))),
            8,
        ),
    )
    s.config = zeros(
        UInt64,
        cld(ccall(Libdl.dlsym(lib, :actuator_controller_config_size), Csize_t, ()), 8),
    )
    ccall(
        Libdl.dlsym(lib, :actuator_controller_configure), Cvoid,
        (Ptr{UInt64}, Ptr{Float64}),
        s.config, collect(Float64, settings)
    )
    ccall(Libdl.dlsym(lib, :actuator_controller_reset), Cvoid, (Ptr{UInt64},), s.memory)
    s.step = Libdl.dlsym(lib, :actuator_controller_step_c)
    return 1.0
end

"""
    step_controller!(s, x_ref, x, w, v_dc, ready)

Run the C controller for one tick.
"""
function step_controller!(s::ControllerSession, x_ref, x, w, v_dc, ready)
    has_d, has_q = Ref(false), Ref(false)
    ccall(
        s.step, Cvoid,
        (
            Float64, Float64, Float64, Float64, Bool, Ptr{UInt64},
            Ref{Float64}, Ref{Bool}, Ref{Float64}, Ref{Bool}, Ptr{UInt64},
        ),
        x_ref, x, w, v_dc, true, s.config, s.i_d_ref, has_d, s.i_q_ref, has_q,
        s.memory
    )
    has_d[] && has_q[] || error("the generated controller produced no output")
    return 1.0
end

# `done` only makes the simulation run the step before it reads the result
controller_i_d(s::ControllerSession, done) = s.i_d_ref[]
controller_i_q(s::ControllerSession, done) = s.i_q_ref[]

@register_symbolic begin_controller!(s::ControllerSession, settings::AbstractVector)::Real
@register_symbolic step_controller!(
    s::ControllerSession,
    x_ref,
    x,
    w,
    v_dc,
    ready,
)::Real
@register_symbolic controller_i_d(s::ControllerSession, done)::Real
@register_symbolic controller_i_q(s::ControllerSession, done)::Real

function GeneratedOuterController(;
        name,
        Ts,
        field_weakening,
        w_weakening,
        w_pos,
        w_speed,
        v_max,
        i_max,
        k_screw,
        J_total,
        p,
        Rs,
        Ls,
        psi_m,
        m_max,
    )
    Ts ≈ CONTROLLER_PERIOD || error(
        "The C in c/ was generated for a period of $CONTROLLER_PERIOD s, not $Ts s. " *
            "Change CONTROLLER_PERIOD and run scripts/generate_c.jl.",
    )
    k = ShiftIndex(Clock(CONTROLLER_PERIOD))
    start = ShiftIndex(SynchToolkit.InitClock())
    t = t_nounits
    @variables x_ref(t) [input = true] x(t) [input = true]
    @variables w(t) [input = true] v_dc(t) [input = true]
    @variables i_d_ref(t) [output = true] i_q_ref(t) [output = true] ready(t) done(t)
    values = [
        ifelse(field_weakening, 1.0, 0.0),
        w_weakening,
        w_pos,
        w_speed,
        v_max,
        i_max,
        k_screw,
        J_total,
        p,
        Rs,
        Ls,
        psi_m,
        m_max,
    ]
    @parameters settings[1:length(CONTROLLER_SETTINGS)] = values
    @parameters (session::ControllerSession) = ControllerSession() [tunable = false]
    eqs = Equation[
        ready(start) ~ begin_controller!(session, settings),
        done(k) ~ step_controller!(
            session, x_ref(k), x(k), w(k), v_dc(k),
            SynchToolkit.Latest()(ready, 0.0)
        ),
        i_d_ref(k) ~ controller_i_d(session, done(k)),
        i_q_ref(k) ~ controller_i_q(session, done(k)),
    ]
    return System(
        eqs, t, [x_ref, x, w, v_dc, i_d_ref, i_q_ref, ready, done],
        [settings, session]; name
    )
end
