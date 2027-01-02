# Runs one group of cases and saves their signals and metrics in runs/. The groups are
# independent, so they can run at the same time:
#
#     julia +dyad-3.6.0 -O0 --project=. scripts/save_runs.jl published
#
# Groups: published, options, damped, sag, sag_margin, cause, larger_branch, filtered,
# slow_nominal, recommended, ripple_sized, sag_depth, cause_nominal_flux, flux_setting, motor_inductance, no_branch, sag_time, sag_bus, temperature, pole_pairs,
# ideal_bus, generated_c, simulation, rig and check. For the size of the damping branch:
# branch_accel_1, branch_accel_2, branch_accel2L_1, branch_accel2L_2, branch_sag2L_1,
# branch_sag2L_2, branch_slow2L_1 and branch_slow2L_2. For the inductance that the filter
# tolerates: the names in MARGINS below, such as margin_check and margin_slow. With an
# inverter that switches: the names in SWITCHING_CASES below, such as switching_all.
#
# Each group takes a few minutes, and a switching group takes about fifteen. After all of
# them, `scripts/run_record.py` collects the metrics in runs/run_record.json.
using FlightControlActuatorDemo
using DyadInterface: symbolic_container
using SciMLBase: remake, solve, successful_retcode
const X = FlightControlActuatorDemo.Examples
const RUNS = joinpath(@__DIR__, "..", "runs")

const PUBLISHED = X.SpoilerActuatorTransient
const DAMPED = X.SpoilerActuatorDampedFilterTransient
# A sag from 270 V to 200 V. `SAG` has the filter that passes the usual check, 25 µF and a
# branch of 75 µF, and a controller at 0.05 ms. `RECOMMENDED` has 100 µF, a branch of 200 µF
# and a controller at 0.25 ms. The values are in the Dyad model
const SAG = X.SpoilerActuatorSagTransient
const RECOMMENDED = X.SpoilerActuatorRecommendedTransient
const GENERATED = X.SpoilerActuatorGeneratedCTransient
const IDEAL = X.SpoilerActuatorSagIdealBusTransient
const SWITCHING = X.SpoilerActuatorSagSwitchingTransient
const PUBLISHED_SAG = (V_drop = 70.0, field_weakening = true, flux_assumed = 1.03)
const DOUBLE_L = (L_filter = 600.0e-6,)
const WORST = (; DOUBLE_L..., C_filter = 20.0e-6, C_branch = 60.0e-6)
const LOW_FILTER = (C_filter = 80.0e-6, C_branch = 160.0e-6)
const RECOMMENDED_WORST = (; DOUBLE_L..., LOW_FILTER...)
# 50 µF and a branch of 80 µF, 20 % low. The drop and the ripple of this filter are below 6 V,
# and it passes the usual check with both supplies. The same for two capacitors of 60 µF,
# but these pass the check only with the generator, which adds damping
const RIPPLE_SIZED = (C_filter = 40.0e-6, C_branch = 64.0e-6)
const EQUAL_SIZED = (C_filter = 48.0e-6, C_branch = 48.0e-6)
const LOAD_AND_DELAY = (air_load = 1.1, next_tick = true)
# The flux that the controllers assume, as a multiple of the nominal value
const NOMINAL_FLUX = (flux_assumed = 1.0,)
# The outer controller sampled every 0.5 ms
const SLOW = (Ts_outer = 5.0e-4,)
# Bus voltages in steady state, and the sag from them to 200 V
const HIGH = (V_bus = 280.0, V_drop = 80.0)
const LOW = (V_bus = 250.0, V_drop = 50.0)
const COLD, HOT = (T_motor = 233.15,), (T_motor = 393.15,)

# Time windows. The motor accelerates in the first. In the second, the ram moves at full
# rate before the sag. Another window covers the 0.1 s after the start of the sag. After
# LATE_START, the sag has settled, the panel is almost closed and the drive draws the most
# power. That window ends when the position loop starts to slow the ram, which `slowing`
# finds.
const ACCELERATING = (0.05, 0.09)
const STEADY = (0.2, 0.3)
const LATE_START = 0.55
const LIMIT = 6.0
# 95 % of the published speed limit of the ram (mm/s)
const RATE = 0.95 * 57.66
# Time (s) inside the limit that ends a transient. It is longer than a period of any
# oscillation of the filter, so an oscillation counts as one long transient
const SETTLED = 5.0e-3

const GROUPS = Dict(
    "published" => [
        ("published", PUBLISHED, (;), 0.8),
        ("published_250", PUBLISHED, (V_bus = 250.0,), 0.12),
        ("published_2L", PUBLISHED, DOUBLE_L, 0.12),
        ("sag_published", PUBLISHED, PUBLISHED_SAG, 0.8),
    ],
    # Changes without a second capacitor: a slower current loop, more resistance, and a slow
    # filter on the link voltage that the drive measures
    "options" => [
        ("slow_loop_2L", PUBLISHED, (; w_current = 2pi * 1000, DOUBLE_L...), 0.12),
        ("series_resistor", PUBLISHED, (R_damping = 0.65,), 0.12),
        ("series_resistor_2L", PUBLISHED, (; R_damping = 0.65, DOUBLE_L...), 0.12),
        ("voltage_filter_2L", PUBLISHED, (; w_voltage = 600.0, DOUBLE_L...), 0.12),
        ("voltage_filter_sag", PUBLISHED, (; w_voltage = 600.0, PUBLISHED_SAG...), 0.8),
    ],
    "damped" => [
        ("damped", DAMPED, (;), 0.8),
        ("damped_2L", DAMPED, DOUBLE_L, 0.8),
        ("damped_250", DAMPED, (V_bus = 250.0,), 0.12),
        ("damped_280", DAMPED, (V_bus = 280.0,), 0.12),
        ("damped_low_C", DAMPED, (C_filter = 20.0e-6, C_branch = 60.0e-6), 0.12),
    ],
    "sag" => [
        ("sag_no_weakening", SAG, (field_weakening = false, flux_assumed = 1.0), 1.0),
        ("sag", SAG, (;), 0.8),
    ],
    "sag_margin" => [
        ("sag_2L", SAG, DOUBLE_L, 0.8),
        ("sag_2L_low_C", SAG, WORST, 0.8),
    ],
    # With twice the inductance, the branch of 75 µF is stable at 270 V, also with the slow
    # outer controller. These runs show what makes the link oscillate in the sag. Each
    # changes one thing.
    "cause" => [
        ("cause_270V", SAG, (; DOUBLE_L..., SLOW..., V_drop = 0.0), 0.8),
        ("cause_slow", SAG, (; DOUBLE_L..., SLOW...), 0.8),
        ("cause_no_weakening", SAG, (; DOUBLE_L..., SLOW..., field_weakening = false), 1.0),
        ("cause_half", SAG, (; DOUBLE_L..., Ts_outer = 2.5e-4), 0.8),
        ("cause_quarter", SAG, (; DOUBLE_L..., Ts_outer = 1.25e-4), 0.8),
        # The link oscillates only while the motor is at its current limit, so a limit 10 %
        # higher removes it
        ("cause_higher_limit", SAG, (; DOUBLE_L..., SLOW..., i_limit = 24.5), 0.8),
        # The same on an ideal bus
        ("cause_slow_ideal", IDEAL, (; DOUBLE_L..., SLOW...), 0.8),
        # With less assumed flux or a slower voltage sensor, the oscillation disappears at this
        # inductance. With 10 % more air load, it returns
        ("cause_flux_2_percent", SAG, (; DOUBLE_L..., SLOW..., flux_assumed = 1.02), 0.8),
        ("cause_sensor_2kHz", SAG, (; DOUBLE_L..., SLOW..., w_voltage = 2pi * 2000), 0.8),
        # The reading error of the air load is 2 %. With 3 % less, there is no oscillation
        ("cause_load_98_percent", SAG, (; DOUBLE_L..., SLOW..., air_load = 0.98), 0.8),
        ("cause_load_97_percent", SAG, (; DOUBLE_L..., SLOW..., air_load = 0.97), 0.8),
        ("cause_sensor_2kHz_load", SAG, (; DOUBLE_L..., SLOW..., w_voltage = 2pi * 2000, air_load = 1.1), 0.8),
    ],
    # Two other corrections with the slow controller, in the same cases as the recommended
    # design: a larger branch, and a filter on the voltage that field weakening reads
    "larger_branch" => [
        ("larger", SAG, (; DOUBLE_L..., SLOW..., C_branch = 150.0e-6), 0.8),
        ("larger_late", SAG, (; DOUBLE_L..., SLOW..., HIGH..., C_branch = 150.0e-6, t_sag = 0.6911), 0.8),
        ("larger_cold", SAG, (; DOUBLE_L..., SLOW..., COLD..., C_branch = 150.0e-6, t_sag = 0.1002), 0.8),
        ("larger_200uF_cold", SAG, (; DOUBLE_L..., SLOW..., COLD..., C_branch = 200.0e-6, t_sag = 0.1002), 0.8),
    ],
    "filtered" => [
        ("filtered", SAG, (; DOUBLE_L..., SLOW..., w_weakening = 4000.0), 0.8),
        ("filtered_late", SAG, (; DOUBLE_L..., SLOW..., HIGH..., w_weakening = 4000.0, t_sag = 0.6911), 0.8),
        ("filtered_cold", SAG, (; DOUBLE_L..., SLOW..., COLD..., w_weakening = 4000.0, t_sag = 0.1002), 0.8),
        ("filtered_1000_late", SAG, (; DOUBLE_L..., SLOW..., HIGH..., w_weakening = 1000.0, t_sag = 0.6911), 0.8),
    ],
    # The slow controller again, now with the nominal inductance
    "slow_nominal" => [
        ("slow_nominal", SAG, (; SLOW...), 0.8),
        ("slow_nominal_late", SAG, (; SLOW..., HIGH..., t_sag = 0.6911), 0.8),
        ("slow_nominal_cold", SAG, (; SLOW..., COLD..., t_sag = 0.1002), 0.8),
    ],
    # The recommended design, and the same filter with a controller at 0.5 ms and a cold
    # motor
    "recommended" => [
        ("recommended", RECOMMENDED, (;), 0.8),
        ("recommended_2L", RECOMMENDED, DOUBLE_L, 0.8),
        ("recommended_2L_low_C", RECOMMENDED, RECOMMENDED_WORST, 0.8),
        ("recommended_filter_slow", RECOMMENDED, (; DOUBLE_L..., SLOW..., COLD..., t_sag = 0.1002), 0.8),
    ],
    # A filter that passes the usual check and a ripple calculation, and the recommended
    # design, with the same controller and the same tolerances
    "ripple_sized" => [
        ("ripple_sized_all", RECOMMENDED, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY...), 0.8),
        # The cause is the same: with a limit that the motor doesn't reach, and with a
        # controller at 0.05 ms, the link is stable
        ("ripple_sized_higher_limit", RECOMMENDED, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., i_limit = 28.0), 0.8),
        ("ripple_sized_fast", RECOMMENDED, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., Ts_outer = 5.0e-5), 0.8),
        ("ripple_sized_no_delay", RECOMMENDED, (; DOUBLE_L..., RIPPLE_SIZED..., air_load = 1.1), 0.8),
        ("ripple_sized_nominal_load", RECOMMENDED, (; DOUBLE_L..., RIPPLE_SIZED..., next_tick = true), 0.8),
        ("recommended_all", RECOMMENDED, (; RECOMMENDED_WORST..., LOAD_AND_DELAY...), 0.8),
        # The same on an ideal bus, such as a stiff supply on a test bench
        ("ripple_sized_ideal", IDEAL, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., Ts_outer = 2.5e-4), 0.8),
        ("ripple_sized_ideal_higher_limit", IDEAL, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., Ts_outer = 2.5e-4, i_limit = 28.0), 0.8),
        ("ripple_sized_ideal_no_delay", IDEAL, (; DOUBLE_L..., RIPPLE_SIZED..., air_load = 1.1, Ts_outer = 2.5e-4), 0.8),
        ("ripple_sized_ideal_nominal_load", IDEAL, (; DOUBLE_L..., RIPPLE_SIZED..., next_tick = true, Ts_outer = 2.5e-4), 0.8),
        # The published inductance, with which the filter also has an impedance margin of 6 dB
        ("ripple_sized_ideal_published_L", IDEAL, (; RIPPLE_SIZED..., LOAD_AND_DELAY..., Ts_outer = 2.5e-4), 0.8),
        ("recommended_all_ideal", IDEAL, (; RECOMMENDED_WORST..., LOAD_AND_DELAY..., Ts_outer = 2.5e-4), 0.8),
    ],
    # The voltage of the sag is our choice. Just above 200 V, the motor does not reach its
    # current limit, and the oscillation disappears. Below 200 V, the ram becomes too slow
    "sag_depth" => [
        ("cause_slow_202_5V", SAG, (; DOUBLE_L..., SLOW..., V_drop = 67.5), 0.8),
        ("ripple_sized_all_202_5V", RECOMMENDED, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., V_drop = 67.5), 0.8),
        ("ripple_sized_all_207_5V", RECOMMENDED, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., V_drop = 62.5), 0.8),
        ("ripple_sized_all_205V", RECOMMENDED, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., V_drop = 65.0), 0.8),
        ("ripple_sized_all_195V", RECOMMENDED, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., V_drop = 75.0), 0.8),
        ("recommended_all_195V", RECOMMENDED, (; RECOMMENDED_WORST..., LOAD_AND_DELAY..., V_drop = 75.0), 0.8),
        ("recommended_all_190V", RECOMMENDED, (; RECOMMENDED_WORST..., LOAD_AND_DELAY..., V_drop = 80.0), 0.8),
        ("recommended_2L_195V", RECOMMENDED, (; DOUBLE_L..., V_drop = 75.0), 0.8),
        ("recommended_2L_190V", RECOMMENDED, (; DOUBLE_L..., V_drop = 80.0), 0.8),
    ],
    # The slow controller with the nominal flux setting. The motor stays below its current limit
    "cause_nominal_flux" => [
        ("cause_nominal_flux", SAG, (; DOUBLE_L..., SLOW..., flux_assumed = 1.0), 0.8),
    ],
    # The controller assumes 3 % more flux than nominal. This keeps voltage in reserve, and it
    # takes current for field weakening. With the nominal value, the motor stays below its
    # current limit, except on an ideal bus with a hot motor and 2 % less flux
    "flux_setting" => [
        ("ripple_sized_nominal_flux", RECOMMENDED, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., NOMINAL_FLUX...), 0.8),
        ("ripple_sized_flux_2_percent", RECOMMENDED, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., flux_assumed = 1.02), 0.8),
        ("ripple_sized_ideal_nominal_flux", IDEAL, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., NOMINAL_FLUX..., Ts_outer = 2.5e-4), 0.8),
        ("ripple_sized_ideal_nominal_flux_hot", IDEAL, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., NOMINAL_FLUX..., HOT..., flux_error = -0.02, Ts_outer = 2.5e-4), 0.8),
        ("recommended_all_ideal_nominal_flux_hot", IDEAL, (; RECOMMENDED_WORST..., LOAD_AND_DELAY..., NOMINAL_FLUX..., HOT..., flux_error = -0.02, Ts_outer = 2.5e-4), 0.8),
        ("recommended_all_ideal_hot", IDEAL, (; RECOMMENDED_WORST..., LOAD_AND_DELAY..., HOT..., flux_error = -0.02, Ts_outer = 2.5e-4), 0.8),
        ("recommended_all_nominal_flux", RECOMMENDED, (; RECOMMENDED_WORST..., LOAD_AND_DELAY..., NOMINAL_FLUX...), 0.8),
        ("recommended_all_cold_high_flux", RECOMMENDED, (; RECOMMENDED_WORST..., LOAD_AND_DELAY..., COLD..., flux_error = 0.02), 0.8),
        ("recommended_all_nominal_flux_cold_high_flux", RECOMMENDED, (; RECOMMENDED_WORST..., LOAD_AND_DELAY..., NOMINAL_FLUX..., COLD..., flux_error = 0.02), 0.8),
        ("ripple_sized_ideal_205V", IDEAL, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., Ts_outer = 2.5e-4, V_drop = 65.0), 0.8),
        ("ripple_sized_ideal_207_5V", IDEAL, (; DOUBLE_L..., RIPPLE_SIZED..., LOAD_AND_DELAY..., Ts_outer = 2.5e-4, V_drop = 62.5), 0.8),
    ],
    # The recommended design with a motor inductance 10 % low, which needs more current for
    # field weakening, and with a slower voltage sensor
    "motor_inductance" => [
        ("low_motor_L", RECOMMENDED, (; DOUBLE_L..., Ls = 0.9 * 0.225e-3), 0.8),
        ("low_motor_L_all", RECOMMENDED, (; RECOMMENDED_WORST..., air_load = 1.1, next_tick = true, Ls = 0.9 * 0.225e-3), 0.8),
        ("recommended_sensor_2kHz_all", RECOMMENDED, (; RECOMMENDED_WORST..., air_load = 1.1, next_tick = true, w_voltage = 2pi * 2000), 0.8),
    ],
    # The sag without a damping branch: the fast controller alone, and two other changes
    "no_branch" => [
        ("no_branch_fast", PUBLISHED, (; PUBLISHED_SAG..., DOUBLE_L..., Ts_outer = 5.0e-5), 0.8),
        ("no_branch_resistor", PUBLISHED, (; PUBLISHED_SAG..., R_damping = 0.65, Ts_outer = 5.0e-5), 0.8),
        ("no_branch_slow_loop", PUBLISHED, (; PUBLISHED_SAG..., DOUBLE_L..., w_current = 2pi * 1000), 0.8),
    ],
    # The sag can start at any time. Many of these times are between two samples of the
    # controller. Twice the inductance, and capacitors 20 % low
    "sag_time" => [
        ("sag_at_60ms", RECOMMENDED, (; RECOMMENDED_WORST..., t_sag = 0.0602), 1.0),
        ("sag_at_100ms", RECOMMENDED, (; RECOMMENDED_WORST..., t_sag = 0.1002), 0.8),
        ("sag_at_600ms", RECOMMENDED, (; RECOMMENDED_WORST..., t_sag = 0.6002), 0.8),
        ("sag_at_690ms", RECOMMENDED, (; RECOMMENDED_WORST..., t_sag = 0.6902), 0.8),
    ],
    # From the highest and the lowest bus voltage in steady state, with twice the
    # inductance. The nominal capacitors are the worst case for the rate
    "sag_bus" => [
        ("sag_280V_at_100ms", RECOMMENDED, (; DOUBLE_L..., HIGH..., t_sag = 0.1002), 0.8),
        ("sag_280V_at_690ms", RECOMMENDED, (; DOUBLE_L..., HIGH..., t_sag = 0.6911), 0.8),
        ("sag_250V_at_100ms", RECOMMENDED, (; DOUBLE_L..., LOW..., t_sag = 0.1002), 0.8),
        # The bus reference falls in 0.2 ms instead of 1 ms
        ("fast_sag_at_100ms", RECOMMENDED, (; DOUBLE_L..., t_sag = 0.1002, t_edge = 0.2e-3), 0.8),
        ("fast_sag_at_690ms", RECOMMENDED, (; DOUBLE_L..., t_sag = 0.6902, t_edge = 0.2e-3), 0.8),
    ],
    # The motor at -40 °C and 120 °C, with the worst flux for each
    "temperature" => [
        ("cold", RECOMMENDED, (; DOUBLE_L..., COLD..., t_sag = 0.1002), 0.8),
        ("hot", RECOMMENDED, (; DOUBLE_L..., HOT..., t_sag = 0.1002), 0.8),
        ("cold_high_flux", RECOMMENDED, (; DOUBLE_L..., COLD..., HIGH..., flux_error = 0.02, t_sag = 0.1002), 0.8),
        ("hot_low_flux", RECOMMENDED, (; RECOMMENDED_WORST..., HOT..., flux_error = -0.02), 0.8),
        # The same as cold_high_flux, with controllers that assume the nominal flux
        ("cold_high_flux_nominal_setting", RECOMMENDED, (; DOUBLE_L..., COLD..., HIGH..., flux_error = 0.02, t_sag = 0.1002, flux_assumed = 1.0), 0.8),
        ("flux_5_percent_high", RECOMMENDED, (; DOUBLE_L..., flux_error = 0.05, t_sag = 0.1002), 0.8),
    ],
    # The source gives no number of pole pairs. Four pairs need another flux setting
    "pole_pairs" => [
        ("sag_3_pole_pairs", RECOMMENDED, (p = 3.0,), 1.0),
        ("sag_4_pole_pairs", RECOMMENDED, (; DOUBLE_L..., p = 4.0), 1.0),
        ("sag_4_pole_pairs_tuned", RECOMMENDED, (; DOUBLE_L..., p = 4.0, flux_assumed = 1.0), 1.0),
        ("sag_6_pole_pairs", RECOMMENDED, (; DOUBLE_L..., p = 6.0), 0.8),
    ],
    "ideal_bus" => [
        ("sag_ideal", IDEAL, (;), 0.8),
        ("sag_ideal_2L", IDEAL, DOUBLE_L, 0.8),
    ],
    "generated_c" => [("generated_c", GENERATED, (;), 0.8)],
)
const BRANCHES = Dict("1" => [25, 40, 50, 75], "2" => [100, 125, 150, 200])

json(x::AbstractString) = "\"$x\""
json(x::Union{Bool, Integer}) = string(x)
json(x::Real) = string(round(x, sigdigits = 7))
json(x::Union{NamedTuple, Dict}) =
    "{" * join(("\"$k\": " * json(v) for (k, v) in pairs(x)), ", ") * "}"
metric(value, unit) = Dict("value" => value, "unit" => unit)

function save_metrics(name, component, inputs, metrics)
    text = Dict(
        "id" => name,
        "component" => "FlightControlActuatorDemo.Examples.$component",
        "inputs" => inputs,
        "metrics" => metrics,
    )
    write(joinpath(RUNS, "$name.metrics.json"), json(text) * "\n")
    values = sort(["$k = $(round(v["value"], sigdigits = 6))" for (k, v) in metrics])
    println(name, ": ", join(values, ", "))
    return flush(stdout)
end

function save_csv(name, names, columns)
    return open(joinpath(RUNS, "$name.csv"), "w") do io
        println(io, join(names, ","))
        for i in eachindex(first(columns))
            println(io, join((round(c[i], sigdigits = 6) for c in columns), ","))
        end
    end
end

within(t, (a, b)) = findall(x -> a <= x < b, t)

"Find the time at which the position loop starts to slow the ram: at `v_max / w_pos` = 1.42 mm."
function slowing(s, m)
    k = findfirst(<(1.42), s[m.x_mm])
    return k === nothing ? s.t[end] : s.t[k]
end

"""
    longest_outside(t, off)

Find the longest time (s) from the first to the last instant of a transient in which `off` is above
`LIMIT`. A transient ends when `off` stays within the limit for `SETTLED`.
"""
function longest_outside(t, off)
    longest, first, last = 0.0, NaN, NaN
    for (now, d) in zip(t, off)
        d > LIMIT || continue
        (isnan(first) || now - last > SETTLED) && (first = now)
        last = now
        longest = max(longest, last - first)
    end
    return longest
end
swing(y) = maximum(y) - minimum(y)
average(t, y) = sum((y[1:(end - 1)] .+ y[2:end]) ./ 2 .* diff(t)) / (t[end] - t[1])

"""
    energy_error(s, m)

Compute the part of the bus energy (%) that the loads, the losses and the stored energy
don't account for. It covers the filter, motor, screw and panel.
"""
function energy_error(s, m)
    t = s.t
    integral(y) = sum((y[1:(end - 1)] .+ y[2:end]) ./ 2 .* diff(t))
    change(y) = y[end] - y[1]
    f, motor, screw, panel = m.filter, m.drive.motor, m.screw, m.spoiler
    p = s.ps
    from_bus = integral(s[m.bus.v] .* s[f.inductor.i])
    lost =
        integral(s[f.P_loss]) +
        integral(s[motor.P_cu]) +
        integral(p[screw.bearing_drag.d] .* s[motor.w] .^ 2) +
        integral(p[screw.seal_drag.d] .* s[screw.ram_mass.v] .^ 2) +
        integral(p[screw.screw_stiffness.d] .* s[screw.screw_stiffness.v_rel] .^ 2) +
        integral(p[panel.attachment.d] .* s[panel.attachment.v_rel] .^ 2) +
        integral(p[panel.hinge_damping.d] .* s[panel.panel.w] .^ 2)
    to_air = -integral(s[panel.air_load.M] .* s[panel.panel.w])
    stored =
        change(p[f.inductor.L] .* s[f.inductor.i] .^ 2) / 2 +
        change(p[f.capacitor.C] .* s[f.capacitor.v] .^ 2) / 2 +
        change(1.5 .* p[motor.Ld] .* s[motor.i_s] .^ 2) / 2 +
        change(p[motor.J] .* s[motor.w] .^ 2) / 2 +
        change(p[screw.ram_mass.m] .* s[screw.ram_mass.v] .^ 2) / 2 +
        change(p[screw.screw_stiffness.c] .* s[screw.screw_stiffness.s_rel] .^ 2) / 2 +
        change(p[panel.attachment.c] .* s[panel.attachment.s_rel] .^ 2) / 2 +
        change(p[panel.panel.J] .* s[panel.panel.w] .^ 2) / 2
    if hasproperty(f, :P_branch)
        lost += integral(s[f.P_branch])
        stored += change(p[f.branch_capacitor.C] .* s[f.branch_capacitor.v] .^ 2) / 2
    end
    return 100 * abs(from_bus - lost - to_air - stored) / from_bus
end

function save_stroke(name, analysis, inputs, stop)
    r = analysis(; stop, inputs...)
    s, m = r.sol, symbolic_container(r)
    successful_retcode(s) || error("$name did not finish")
    t = s.t
    link, bus, current = s[m.filter.v_link], s[m.bus.v], s[m.drive.motor.i_s]
    rate = s[m.rate_mm_s]
    off = abs.(link .- bus)
    k = within(t, ACCELERATING)
    in_sag = analysis in (SAG, RECOMMENDED, GENERATED, IDEAL) || haskey(inputs, :V_drop)
    metrics = Dict(
        "accel_deviation" => metric(maximum(off[k]), "V"),
        "lowest_link" => metric(minimum(link[k]), "V"),
        "highest_link" => metric(maximum(link[k]), "V"),
        "peak_power" => metric(maximum(s[m.P_drive][k]), "W"),
        "peak_current" => metric(maximum(current), "A"),
    )
    # Split the deviation: the average over 1 ms is the voltage drop, and the rest is ripple
    g = (ACCELERATING[1] - 5.0e-4):1.0e-5:(ACCELERATING[2] + 5.0e-4)
    d = s(g, idxs = m.link_deviation).u
    use = s(g, idxs = m.drive.inverter.use).u
    metrics["peak_voltage_use"] = metric(100 * maximum(use), "%")
    # The requirement: how far the link goes from the bus, and for how long
    e = ACCELERATING[1]:1.0e-5:stop
    whole = abs.(s(e, idxs = m.link_deviation).u)
    metrics["longest_outside"] = metric(1000 * longest_outside(e, whole), "ms")
    # Both the even grid and the steps of the solver, so that no peak is missed
    metrics["stroke_deviation"] =
        metric(max(maximum(whole), maximum(off[t .>= ACCELERATING[1]])), "V")
    slow = [sum(d[(j - 50):(j + 50)]) / 101 for j in 51:(length(d) - 50)]
    metrics["drop"] = metric(maximum(abs, slow), "V")
    # The duty cycle of the supply's rectifier has to stay below its limit of 1
    hasproperty(m.bus, :rectifier) &&
        (metrics["rectifier_use"] = metric(100 * maximum(s[m.bus.rectifier.use]), "%"))
    metrics["ripple"] = metric(maximum(abs, d[51:(end - 50)] .- slow), "V")
    if stop > 0.7
        slow_down = slowing(s, m)
        if startswith(name, "cause_")
            # The windows of the live request
            metrics["request_deviation"] = metric(maximum(off[within(t, (0.55, 0.69))]), "V")
            metrics["request_rate"] = metric(minimum(rate[within(t, (0.09, 0.69))]), "mm/s")
            # When the motor reaches its current limit late in the sag, and when the link
            # starts to oscillate. NaN isn't valid in JSON, so a run without one of these
            # events doesn't have its metric
            g = LATE_START:1.0e-5:slow_down
            amps = s(g, idxs = m.drive.motor.i_s).u
            metrics["late_peak_current"] = metric(maximum(amps), "A")
            k = findfirst(>(0.995 * get(inputs, :i_limit, 22.29)), amps)
            k === nothing || (metrics["limit_reached"] = metric(1000 * (g[k] - 0.35), "ms"))
            z = s((LATE_START - 5.0e-4):1.0e-5:slow_down, idxs = m.link_deviation).u
            k = findfirst(j -> abs(z[j] - sum(z[(j - 50):(j + 50)]) / 101) > 0.5, 51:(length(z) - 50))
            k === nothing || (metrics["oscillation_start"] = metric(1000 * (g[k] - 0.35), "ms"))
            amplitude, frequency = oscillation(s(g, idxs = m.link_deviation).u, 1.0e-5)
            metrics["oscillation"] = metric(amplitude, "V")
            metrics["oscillation_frequency"] = metric(frequency, "Hz")
        end
        if slow_down > LATE_START
            # Late in the stroke, the same split into a voltage drop and a ripple
            z = s((LATE_START - 5.0e-4):1.0e-5:slow_down, idxs = m.link_deviation).u
            mean = [sum(z[(j - 50):(j + 50)]) / 101 for j in 51:(length(z) - 50)]
            metrics["late_ripple"] = metric(maximum(abs, z[51:(end - 50)] .- mean), "V")
        end
        g = ACCELERATING[2]:1.0e-4:slow_down
        v = s(g, idxs = m.rate_mm_s).u
        metrics["lowest_rate"] = metric(minimum(v), "mm/s")
        # How long the ram is below 95 % of its speed limit
        metrics["time_too_slow"] = metric(0.1 * count(<(RATE), v), "ms")
        for (label, window) in (("steady", STEADY), ("late", (LATE_START, slow_down)))
            k = within(t, window)
            merge!(
                metrics,
                Dict(
                    "$(label)_rate" => metric(average(t[k], rate[k]), "mm/s"),
                    "$(label)_lowest_rate" => metric(minimum(rate[k]), "mm/s"),
                    "$(label)_deviation" => metric(maximum(off[k]), "V"),
                    "$(label)_lowest_link" => metric(minimum(link[k]), "V"),
                    "$(label)_highest_link" => metric(maximum(link[k]), "V"),
                    "$(label)_current" => metric(average(t[k], current[k]), "A"),
                    "$(label)_power" =>
                        metric(average(t[k], s[m.P_drive][k]), "W"),
                    "$(label)_filter_loss" =>
                        metric(average(t[k], s[m.filter.P_loss][k]), "W"),
                    "$(label)_copper_loss" =>
                        metric(average(t[k], s[m.drive.motor.P_cu][k]), "W"),
                ),
            )
        end
        closed = findfirst(<(1.0), s[m.x_mm])
        merge!(
            metrics,
            Dict(
                "time_to_close" => metric(t[closed] - 0.05, "s"),
                "start_angle" => metric(s[m.spoiler.delta_deg][1], "deg"),
                "final_angle" => metric(s[m.spoiler.delta_deg][end], "deg"),
                "final_ram" => metric(s[m.x_mm][end], "mm"),
                "energy_error" => metric(energy_error(s, m), "%"),
            ),
        )
    end
    # The start of the sag and the stop of the ram are short transients. They have their own
    # numbers
    t_sag = get(inputs, :t_sag, 0.35)
    entry = (t_sag, t_sag + 0.1)
    for (label, (first, last)) in (("entry", entry), ("arrival", (slowing(s, m), stop)))
        (label == "entry" ? in_sag && stop > entry[2] : stop > 0.7) || continue
        g = first:1.0e-5:min(last, stop)
        d = abs.(s(g, idxs = m.link_deviation).u)
        merge!(
            metrics,
            Dict(
                "$(label)_deviation" => metric(maximum(d), "V"),
                "$(label)_time_outside" => metric(0.01 * count(>(LIMIT), d), "ms"),
                "$(label)_lowest_link" =>
                    metric(minimum(s(g, idxs = m.filter.v_link).u), "V"),
                "$(label)_highest_link" =>
                    metric(maximum(s(g, idxs = m.filter.v_link).u), "V"),
            ),
        )
    end
    signals = [
        "link_V" => m.filter.v_link, "bus_V" => m.bus.v, "power_W" => m.P_drive,
        "rate_mm_s" => m.rate_mm_s, "ram_mm" => m.x_mm,
        "spoiler_deg" => m.spoiler.delta_deg, "i_d_A" => m.drive.motor.i_d,
        "i_q_A" => m.drive.motor.i_q, "current_A" => m.drive.motor.i_s,
    ]
    # 20 µs in the window that matters, which resolves the 1.8 kHz oscillation. The time
    # counts from the command, or from the sag. With fewer than five pole pairs, the link
    # oscillates earlier. The two runs of the replay show how the oscillation grows.
    onset = name in ("ripple_sized_all", "recommended_all") ? 0.63 : get(inputs, :p, 5.0) < 5 ? 0.6 : 0.65
    start, zero = in_sag ? (onset, 0.35) : (0.045, 0.05)
    grid = start:2.0e-5:(start + 0.05)
    values(g, x) = [s(g, idxs = last(y)).u for y in x]
    window = values(grid, signals[[1, 2, 3, 4, 7, 8, 9]])
    save_csv(
        name,
        ["time_ms"; first.(signals[[1, 2, 3, 4, 7, 8, 9]]); "deviation_V"],
        [1000 .* (grid .- zero), window..., abs.(window[1] .- window[2])],
    )
    # The start of the sag, where the corrections differ in the ram speed
    if name in ("sag", "sag_2L") || endswith(name, "cold")
        g = (t_sag - 2.0e-3):2.0e-5:(t_sag + 1.5e-2)
        shown = signals[[1, 2, 4]]
        save_csv(
            "$(name)_entry",
            ["time_ms"; first.(shown)],
            [1000 .* (g .- t_sag), values(g, shown)...],
        )
    end
    if stop > 0.7
        g = 0:1.0e-3:stop
        save_csv(
            "$(name)_stroke",
            ["time_s"; first.(signals)],
            [collect(g), values(g, signals)...],
        )
    end
    if name == "generated_c"
        blocks = RECOMMENDED(; stop, inputs...)
        b = symbolic_container(blocks)
        g = 0:5.0e-4:stop
        d =
            s(g, idxs = m.spoiler.delta_deg).u .-
            blocks.sol(g, idxs = b.spoiler.delta_deg).u
        metrics["largest_difference_from_blocks"] = metric(maximum(abs, d), "deg")
        g = 0:5.0e-5:stop
        d =
            s(g, idxs = m.link_deviation).u .-
            blocks.sol(g, idxs = b.link_deviation).u
        metrics["largest_link_difference_from_blocks"] = metric(maximum(abs, d), "V")
    end
    component = Dict(
        PUBLISHED => "SpoilerActuator",
        DAMPED => "SpoilerActuatorDampedFilter",
        SAG => "SpoilerActuatorSag",
        # The same model with the larger filter capacitor
        RECOMMENDED => "SpoilerActuatorSag",
        GENERATED => "SpoilerActuatorGeneratedC",
        IDEAL => "SpoilerActuatorSagIdealBus",
    )[analysis]
    analysis == RECOMMENDED && (inputs = (; C_filter = 100.0e-6, C_branch = 200.0e-6, Ts_outer = 2.5e-4, inputs...))
    return save_metrics(name, component, inputs, metrics)
end

"""
    save_branch(kind, C_uF)

Save the largest difference (V) between link and bus for one branch capacitor and several
branch resistors.
"""
function save_branch(kind, C_uF)
    accelerating = startswith(kind, "accel")
    inputs = endswith(kind, "2L") ? DOUBLE_L : (;)
    startswith(kind, "slow") && (inputs = (; inputs..., SLOW...))
    metrics = Dict{String, Any}()
    for R_branch in (1.0, 1.5, 2.0, 3.0)
        r = SAG(; stop = accelerating ? ACCELERATING[2] : 0.75, C_branch = C_uF * 1.0e-6, R_branch, inputs...)
        s, m = r.sol, symbolic_container(r)
        k = within(s.t, accelerating ? ACCELERATING : (LATE_START, slowing(s, m)))
        off = maximum(abs.(s[m.filter.v_link][k] .- s[m.bus.v][k]))
        metrics["deviation_$(R_branch)_ohm"] = metric(off, "V")
    end
    return save_metrics(
        "branch_$(kind)_$C_uF",
        "SpoilerActuatorSag",
        (; C_branch = C_uF * 1.0e-6, R_branch = "1.0, 1.5, 2.0 and 3.0", inputs...),
        metrics,
    )
end

"""
Save the usual check of both filters: the largest power of the actuator as a constant-power load.
"""
function save_checks()
    for (filter, analysis) in
        (("published", X.PublishedFilterCheckTransient), ("damped", X.DampedFilterCheckTransient)),
            V_bus in (270, 200), (size, L_filter) in (("", 300.0e-6), ("_2L", 600.0e-6))

        inputs = (; L_filter, V_drop = 270.0 - V_bus)
        r = analysis(; inputs...)
        s, m = r.sol, symbolic_container(r)
        successful_retcode(s) || error("the check did not finish")
        # The load steps up at 30 ms. An oscillation that dies out is gone 25 ms later
        link(a, b) = s(a:1.0e-6:b, idxs = m.filter.v_link).u
        metrics = Dict(
            "swing_after_step" => metric(swing(link(0.0301, 0.033)), "V"),
            "remaining_swing" => metric(swing(link(0.055, 0.06)), "V"),
        )
        name = "check_$(filter)_$(V_bus)V$size"
        g = 0.0:1.0e-5:0.06
        save_csv(
            name, ["time_ms", "link_V", "bus_V"],
            [1000 .* g, s(g, idxs = m.filter.v_link).u, s(g, idxs = m.bus.v).u],
        )
        save_metrics(
            name, filter == "damped" ? "DampedFilterCheck" : "PublishedFilterCheck", inputs, metrics,
        )
    end
    return
end

"Save the first 40 ms of the published simulation, with its own controller and motor model."
function save_simulation()
    ideal, real = X.PublishedActuatorTransient, X.PublishedActuatorGeneratorBusTransient
    for (name, analysis, R_damping) in (
            ("simulation", ideal, 0.12), ("simulation_fix", ideal, 0.65),
            ("simulation_bus", real, 0.12), ("simulation_bus_fix", real, 0.65),
        )
        r = analysis(; R_damping)
        s, m = r.sol, symbolic_container(r)
        # The published time axis starts at the command
        t = s.t .- 0.005
        link, w = s[m.filter.v_link], s[m.motor.rotor.w]
        bus, current = s[m.bus.v], s[m.filter.inductor.i]
        k = within(t, (0.01, 0.03))
        early = within(t, (0.01, 0.021))
        middle = sum(link[early]) / length(early)
        up = [t[j] for j in early if link[j] <= middle < link[j + 1]]
        metrics = Dict(
            "lowest_link" => metric(minimum(link[k]), "V"),
            "highest_link" => metric(maximum(link[k]), "V"),
            "lowest_bus" => metric(minimum(bus[k]), "V"),
            "highest_bus" => metric(maximum(bus[k]), "V"),
            "highest_current" => metric(maximum(current[k]), "A"),
            "time_to_1700" => metric(1000 * t[findfirst(>(1700), w)], "ms"),
            "largest_speed" => metric(maximum(w), "rad/s"),
            # Before the motor reaches its speed limit, a stable link only drifts
            "growing_swing" => metric(swing(link[within(t, (0.017, 0.0195))]), "V"),
        )
        if R_damping < 0.5
            f = (length(up) - 1) / (up[end] - up[1])
            metrics["frequency"] = metric(f, "Hz")
        end
        g = 0.005:2.0e-5:0.04
        save_csv(
            name,
            ["time_ms", "link_V", "speed_rad_s", "bus_V", "supply_A"],
            [
                1000 .* (g .- 0.005), s(g, idxs = m.filter.v_link).u,
                s(g, idxs = m.motor.rotor.w).u, s(g, idxs = m.bus.v).u,
                s(g, idxs = m.filter.inductor.i).u,
            ],
        )
        component = analysis === ideal ? "PublishedActuator" : "PublishedActuatorGeneratorBus"
        save_metrics(name, component, (; R_damping), metrics)
    end
    return
end

# For which inductances the damped filter oscillates, as a multiple of the published 300 µH.
# All at 200 V. The slow controller makes the link oscillate only in a range, so its own
# scan has small steps
const STEPS = [0.25, 0.5, 0.75, (1:0.5:7)...]
const COARSE_STEPS = [1, 1.5, 1.75, 2, 2.5, 3, 4]
const FINE_STEPS = [0.25, 0.5, 0.75, 1, 1.25, 1.4, 1.5, 1.6, 1.75, 2, 2.5, 3, 3.25, 3.5, 3.75, 4, 5, 6, 7]
const LOW_C = (C_filter = 20.0e-6, C_branch = 60.0e-6)
const FILTER = (C_filter = 100.0e-6, C_branch = 200.0e-6)
# The slow controller, and the changes that could stop the oscillation
const DESIGNS = Dict(
    "slow" => SLOW,
    "filter" => (; SLOW..., w_weakening = 4000.0),
    "current" => (; SLOW..., i_limit = 24.5),
    "capacitor" => (; SLOW..., C_branch = 150.0e-6),
    "half" => (; Ts_outer = 2.5e-4),
    "fast" => (;),
    # The recommended design: 100 µF and a branch of 200 µF, with a controller at 0.25 ms.
    # And the same filter at 0.5 ms
    "recommended" => (; FILTER..., Ts_outer = 2.5e-4),
    "recommended_slow" => (; FILTER..., SLOW...),
)
# Each design under the same conditions. "worst" is a motor with four pole pairs and
# capacitors 20 % low, "load" is 10 % more air load, and with "delay" the results of the
# outer controller act one sample later
const FOUR = (p = 4.0, flux_assumed = 1.0)
const MORE, DELAY = (air_load = 1.1,), (next_tick = true,)
const CONDITIONS = Dict(
    "" => (;), "_worst" => (; FOUR..., LOW_C...), "_load" => MORE, "_delay" => DELAY,
    "_all" => (; FOUR..., LOW_C..., MORE..., DELAY...),
)
function condition(design, change)
    # Capacitors 20 % low: also the larger ones of a design
    haskey(change, :C_branch) || return change
    return (; change..., (k => 0.8 * design[k] for k in (:C_branch, :C_filter) if haskey(design, k))...)
end
const MARGINS = Dict(
    ("margin_$d$c" => ((; design..., condition(design, change)...), d == "slow" && c == "" ? FINE_STEPS : c == "" ? STEPS : COARSE_STEPS)
        for (d, design) in DESIGNS for (c, change) in CONDITIONS)...,
    "margin_check" => ((;), STEPS),
    # One more case with everything combined: a cold motor with 2 % more flux
    "margin_recommended_all_cold" => ((; Ts_outer = 2.5e-4, CONDITIONS["_all"]..., LOW_FILTER..., COLD..., flux_error = 0.02), COARSE_STEPS),
    # Everything combined on an ideal bus, which doesn't damp the filter
    "margin_recommended_all_ideal" => ((; Ts_outer = 2.5e-4, CONDITIONS["_all"]..., LOW_FILTER...), COARSE_STEPS),
    "margin_100_100uF_all_ideal" => ((; Ts_outer = 2.5e-4, CONDITIONS["_all"]..., C_filter = 80.0e-6, C_branch = 80.0e-6), COARSE_STEPS),
    # The filter sized for the ripple, 20 % low, with a motor of five pole pairs
    "margin_50_80uF" => ((; Ts_outer = 2.5e-4, RIPPLE_SIZED..., LOAD_AND_DELAY...), COARSE_STEPS),
    "margin_50_80uF_ideal" => ((; Ts_outer = 2.5e-4, RIPPLE_SIZED..., LOAD_AND_DELAY...), COARSE_STEPS),
    "margin_fast_all_ideal" => ((; Ts_outer = 5.0e-5, CONDITIONS["_all"]...), COARSE_STEPS),
    # The check at the power that the actuator takes when the link oscillates in the sag
    "margin_check_2500W" => ((; P = 2500.0), STEPS),
    # The check with capacitors 20 % low, which sets the size of the branch
    ("margin_check_$(c)uF" => ((; C_filter = 20.0e-6, C_branch = 0.8e-6 * c), COARSE_STEPS) for c in (50, 60, 75))...,
    # The check of the recommended filter, and the same with capacitors 20 % low
    "margin_check_recommended" => (FILTER, COARSE_STEPS),
    "margin_check_50_80uF" => (RIPPLE_SIZED, COARSE_STEPS),
    "margin_check_60_60uF" => (EQUAL_SIZED, COARSE_STEPS),
    # The check on an ideal bus, which does not damp the filter
    "margin_check_ideal" => ((;), COARSE_STEPS),
    "margin_check_75uF_ideal" => ((; C_filter = 20.0e-6, C_branch = 60.0e-6), COARSE_STEPS),
    "margin_check_50_80uF_ideal" => (RIPPLE_SIZED, COARSE_STEPS),
    "margin_check_60_60uF_ideal" => (EQUAL_SIZED, COARSE_STEPS),
    "margin_check_recommended_low_C_ideal" => (LOW_FILTER, COARSE_STEPS),
    "margin_check_recommended_low_C" => (LOW_FILTER, COARSE_STEPS),
    # A motor with six pole pairs needs less current, so it reaches its limit only with more
    # air load
    "margin_6_pole_pairs" => ((; SLOW..., p = 6.0), COARSE_STEPS),
    "margin_6_pole_pairs_load" => ((; SLOW..., LOW_C..., p = 6.0, air_load = 1.4), COARSE_STEPS),
    # Smaller changes with the slow controller: nominal flux in the controllers, and a ram 2
    # % slower
    "margin_flux" => ((; SLOW..., flux_assumed = 1.0), COARSE_STEPS),
    "margin_speed" => ((; SLOW..., v_limit = 0.0565), COARSE_STEPS),
    "margin_speed_load" => ((; SLOW..., v_limit = 0.0565, MORE...), COARSE_STEPS),
)

"Find the frequency (Hz) of an oscillation from its zero crossings, on a grid of 10 µs."
function frequency(x)
    crossings = [j + x[j] / (x[j] - x[j + 1]) for j in 1:(length(x) - 1) if (x[j] < 0) != (x[j + 1] < 0)]
    return length(crossings) < 3 ? 0.0 : (length(crossings) - 1) / 2 / (1.0e-5 * (crossings[end] - crossings[1]))
end

"""
    impedance_margin(r, P)

Find the distance (dB) between the impedance of the constant-power load, `V^2 / P`, and the highest output
impedance of the filter on an ideal bus. A common rule asks for 6 dB.
"""
function impedance_margin(r, P)
    f = symbolic_container(r).filter
    value(x) = r.sol.ps[x]
    highest = maximum(2pi .* exp10.(2:0.0005:4)) do w
        series = value(f.R_damping) + value(f.R_winding) + im * w * value(f.L)
        capacitor = value(f.R_capacitor) + 1 / (im * w * value(f.C))
        branch = value(f.R_branch) + 1 / (im * w * value(f.C_branch))
        return abs(1 / (1 / series + 1 / capacitor + 1 / branch))
    end
    return 20 * log10(r.sol(0.029, idxs = f.v_link)^2 / P / highest)
end

"""
Save the oscillation that remains for each inductance. In the check, this is half the swing 25 ms after the
step of the load. In the actuator, it is the largest ripple late in the sag.
"""
function save_margin(name)
    change, multiples = MARGINS[name]
    check = startswith(name, "margin_check")
    stiff = endswith(name, "_ideal")
    analysis = stiff ? IDEAL : SAG
    load_step = stiff ? X.DampedFilterCheckIdealBusTransient : X.DampedFilterCheckTransient
    impedance = Dict{Float64, Float64}()
    rows = map(multiples) do multiple
        L_filter = 300.0e-6 * multiple
        if check
            r = load_step(; V_drop = 70.0, L_filter, P = 4600.0, change...)
            v = symbolic_container(r).filter.v_link
            stiff && (impedance[multiple] = impedance_margin(r, 4600.0))
            return (swing(r.sol(0.055:1.0e-6:0.06, idxs = v).u) / 2, 0.0, 0.0, 0.0, 0.0)
        end
        r = analysis(; stop = 0.8, L_filter, change...)
        s, m = r.sol, symbolic_container(r)
        successful_retcode(s) || error("the run did not finish")
        g = 0.05:1.0e-5:0.8
        d = s(g, idxs = m.link_deviation).u
        late = d[within(g, (LATE_START - 5.0e-4, slowing(s, m)))]
        rate = s(ACCELERATING[2]:1.0e-4:slowing(s, m), idxs = m.rate_mm_s).u
        mean = [sum(late[(j - 50):(j + 50)]) / 101 for j in 51:(length(late) - 50)]
        ripple = late[51:(end - 50)] .- mean
        size = maximum(abs, ripple)
        # The frequency over the last 10 ms, in which the oscillation has its full size
        return (
            size, 1000 * longest_outside(g, abs.(d)), minimum(rate), 0.1 * count(<(RATE), rate),
            size < 1 ? 0.0 : frequency(ripple[(end - 1000):end]),
        )
    end
    left, outside, rates, slow, frequencies = (getindex.(rows, k) for k in 1:5)
    # Stable: the oscillation dies out, and no transient of the link is longer than 10 ms
    unstable = [x for (x, a, t) in zip(multiples, left, outside) if a >= 1 || t > 10]
    above = filter(>(1), unstable)
    save_csv(
        name, ["inductance_ratio", "oscillation_V", "longest_outside_ms", "lowest_rate_mm_s", "time_too_slow_ms", "frequency_Hz"],
        [collect(Float64, multiples), left, outside, rates, slow, frequencies],
    )
    save_metrics(
        name, check ? (stiff ? "DampedFilterCheckIdealBus" : "DampedFilterCheck") : stiff ? "SpoilerActuatorSagIdealBus" : "SpoilerActuatorSag",
        (; V_drop = 70.0, change...),
        Dict(
            ("impedance_margin_$(round(Int, k))L" => metric(v, "dB") for (k, v) in impedance if k in (1, 2, 3))...,
            # The largest value up to which the filter is stable, from the published value
            "tolerated_inductance" => metric(
                isempty(above) ? multiples[end] : maximum(filter(<(above[1]), multiples)), "times",
            ),
            "smallest_unstable" => metric(isempty(unstable) ? 0 : unstable[1], "times"),
            "largest_oscillation" => metric(maximum(left), "V"),
            "longest_outside" => metric(maximum(outside), "ms"),
            "lowest_rate" => metric(minimum(rates), "mm/s"),
            # The requirement goes up to twice the published inductance
            "longest_outside_2L" => metric(maximum(outside[multiples .<= 2]), "ms"),
            "lowest_rate_2L" => metric(minimum(rates[multiples .<= 2]), "mm/s"),
            # How long the ram is below 95 % of its speed limit
            "time_too_slow_2L" => metric(maximum(slow[multiples .<= 2]), "ms"),
            # Zero if there is no oscillation of 1 V or more
            "lowest_frequency" => metric(minimum(filter(>(0), frequencies); init = Inf) |> x -> isfinite(x) ? x : 0.0, "Hz"),
            "highest_frequency" => metric(maximum(frequencies), "Hz"),
        ),
    )
    return
end

# The filter that passes the usual check, with the controller at 0.05 ms, and the
# recommended design. "all" has twice the inductance, capacitors 20 % low, 10 % more air
# load and one sample of delay. The switching pattern turns with the rotor, so the numbers
# are limits of the ram speed in 0.1 mm/s
const SMALL = (; C_filter = 25.0e-6, C_branch = 75.0e-6, Ts_outer = 5.0e-5)
const SMALL_ALL = (; DOUBLE_L..., LOW_C..., MORE..., DELAY..., Ts_outer = 5.0e-5)
const RECOMMENDED_ALL = (; RECOMMENDED_WORST..., MORE..., DELAY...)
const MOTORS = Dict("4_pole_pairs" => FOUR, "6_pole_pairs" => (p = 6.0,))
# A dead time that the drive compensates has almost no effect, as if there were none
const IDEAL_SWITCH = (t_dead = 0.0,)
# Capacitors between the two designs: the filter capacitor and the branch, in µF
const BETWEEN = ((50, 80), (60, 120), (60, 180), (80, 80), (80, 160), (80, 240), (100, 100), (100, 300))
const SWITCHING_CASES = Dict(
    "switching" => SMALL,
    "switching_slow" => (; SMALL..., DOUBLE_L..., SLOW...),
    "switching_slow_no_dead_time" => (; SMALL..., DOUBLE_L..., SLOW..., IDEAL_SWITCH...),
    "switching_all" => SMALL_ALL,
    "switching_all_no_dead_time" => (; SMALL_ALL..., IDEAL_SWITCH...),
    "switching_all_569" => (; SMALL_ALL..., v_limit = 0.0569),
    ("switching_all_$m" => (; SMALL_ALL..., motor...) for (m, motor) in MOTORS)...,
    # Capacitors between the two designs, with the controller at 0.25 ms
    ("switching_all_$(a)_$(b)uF" => (; RECOMMENDED_ALL..., C_filter = 0.8e-6 * a, C_branch = 0.8e-6 * b) for (a, b) in BETWEEN)...,
    ("switching_all_$(a)_$(b)uF_no_dead_time" => (; RECOMMENDED_ALL..., C_filter = 0.8e-6 * a, C_branch = 0.8e-6 * b, IDEAL_SWITCH...) for (a, b) in BETWEEN)...,
    # The smaller filters with a controller at 0.05 ms, which prevents the oscillation
    "switching_all_50_80uF_fast" => (; RECOMMENDED_ALL..., RIPPLE_SIZED..., Ts_outer = 5.0e-5),
    "switching_all_50_80uF_fast_no_dead_time" => (; RECOMMENDED_ALL..., RIPPLE_SIZED..., Ts_outer = 5.0e-5, IDEAL_SWITCH...),
    "switching_all_60_60uF_fast" => (; RECOMMENDED_ALL..., EQUAL_SIZED..., Ts_outer = 5.0e-5),
    "switching_all_60_60uF_fast_no_dead_time" => (; RECOMMENDED_ALL..., EQUAL_SIZED..., Ts_outer = 5.0e-5, IDEAL_SWITCH...),
    # The flux setting of the controllers: the nominal value instead of 3 % more
    "switching_all_50_80uF_nominal_flux" => (; RECOMMENDED_ALL..., RIPPLE_SIZED..., NOMINAL_FLUX...),
    "switching_all_50_80uF_nominal_flux_no_dead_time" => (; RECOMMENDED_ALL..., RIPPLE_SIZED..., NOMINAL_FLUX..., IDEAL_SWITCH...),
    "recommended_switching_all_nominal_flux" => (; RECOMMENDED_ALL..., NOMINAL_FLUX...),
    "recommended_switching_all_cold_high_flux" => (; RECOMMENDED_ALL..., COLD..., flux_error = 0.02),
    "recommended_switching_all_cold_high_flux_no_dead_time" => (; RECOMMENDED_ALL..., COLD..., flux_error = 0.02, IDEAL_SWITCH...),
    "recommended_switching_all_nominal_flux_cold_high_flux" => (; RECOMMENDED_ALL..., NOMINAL_FLUX..., COLD..., flux_error = 0.02),
    "switching_all_60_60uF_fast_569" => (; RECOMMENDED_ALL..., EQUAL_SIZED..., Ts_outer = 5.0e-5, v_limit = 0.0569),
    "recommended_switching" => RECOMMENDED_WORST,
    "recommended_switching_all" => RECOMMENDED_ALL,
    "recommended_switching_all_slow" => (; RECOMMENDED_ALL..., SLOW...),
    "recommended_switching_all_569" => (; RECOMMENDED_ALL..., v_limit = 0.0569),
    "recommended_switching_all_569_hot" => (; RECOMMENDED_ALL..., v_limit = 0.0569, HOT...),
    "recommended_switching_all_565_hot" => (; RECOMMENDED_ALL..., v_limit = 0.0565, HOT...),
    "recommended_switching_all_573_cold" => (; RECOMMENDED_ALL..., v_limit = 0.0573, COLD...),
    ("recommended_switching_all_$m" => (; RECOMMENDED_ALL..., motor...) for (m, motor) in MOTORS)...,
    # Without dead time, the link has less damping
    "recommended_switching_all_no_dead_time" => (; RECOMMENDED_ALL..., IDEAL_SWITCH...),
    "recommended_switching_all_569_no_dead_time" => (; RECOMMENDED_ALL..., v_limit = 0.0569, IDEAL_SWITCH...),
    "recommended_switching_all_569_hot_no_dead_time" => (; RECOMMENDED_ALL..., v_limit = 0.0569, HOT..., IDEAL_SWITCH...),
    "recommended_switching_all_565_hot_no_dead_time" => (; RECOMMENDED_ALL..., v_limit = 0.0565, HOT..., IDEAL_SWITCH...),
    "recommended_switching_all_573_cold_no_dead_time" => (; RECOMMENDED_ALL..., v_limit = 0.0573, COLD..., IDEAL_SWITCH...),
    ("recommended_switching_all_$(m)_no_dead_time" => (; RECOMMENDED_ALL..., motor..., IDEAL_SWITCH...) for (m, motor) in MOTORS)...,
)

"""
    oscillation(d, step)

Find the largest part of `d` between 300 Hz and 1700 Hz. The result is its amplitude and its frequency. Windows of
20 ms with a smooth start and end separate it from slow changes and from the ripple.
"""
function oscillation(d, step)
    n = round(Int, 0.02 / step)
    window = [0.5 - 0.5 * cos(2pi * i / n) for i in 0:(n - 1)]
    best = (0.0, 0.0)
    for start in 1:(n ÷ 2):(length(d) - n + 1)
        part = d[start:(start + n - 1)]
        part = (part .- sum(part) / n) .* window
        for f in 300:10:1700
            amplitude = 4 / n * abs(sum(part[i] * cis(-2pi * f * i * step) for i in 1:n))
            best = max(best, (amplitude, Float64(f)))
        end
    end
    return best
end

"""
Save a stroke with an inverter that switches, which adds the ripple to the link. The requirement applies to
the instantaneous voltage. The average over one switching period shows the slow movement.
"""
function save_switching(name, inputs)
    stop, step = 0.72, 2.0e-6
    r = SWITCHING(; stop, saveat = step, inputs...)
    s, m = r.sol, symbolic_container(r)
    successful_retcode(s) || error("the run did not finish")
    g = ACCELERATING[1]:step:(stop - step)
    d = s(g, idxs = m.link_deviation).u
    period = round(Int, 50.0e-6 / step)
    sums = cumsum([0.0; d])
    # Each average is centered on its time
    mean = [(sums[j + period] - sums[j]) / period for j in 1:(length(d) - period + 1)]
    middle = (1:length(mean)) .+ period ÷ 2
    ripple, h = abs.(d[middle] .- mean), g[middle]
    at(window) = findall(t -> window[1] <= t < window[2], h)
    late = at((LATE_START, slowing(s, m)))
    e = ACCELERATING[2]:1.0e-4:slowing(s, m)
    amplitude, frequency = oscillation(mean[late[1:5:end]], 5 * step)
    metrics = Dict(
        "oscillation" => metric(amplitude, "V"),
        "oscillation_frequency" => metric(frequency, "Hz"),
        "accel_deviation" => metric(maximum(abs, mean[at(ACCELERATING)]), "V"),
        "stroke_deviation" => metric(maximum(abs, d), "V"),
        "late_deviation" => metric(maximum(abs, mean[late]), "V"),
        "longest_outside" => metric(1000 * longest_outside(h, abs.(mean)), "ms"),
        "ripple" => metric(maximum(ripple[at((0.06, slowing(s, m)))]), "V"),
        "instantaneous_deviation" => metric(maximum(abs, d[middle][late]), "V"),
        "instantaneous_outside" => metric(1000 * longest_outside(g, abs.(d)), "ms"),
        "lowest_rate" => metric(minimum(s(e, idxs = m.rate_mm_s).u), "mm/s"),
        "time_too_slow" => metric(0.1 * count(<(RATE), s(e, idxs = m.rate_mm_s).u), "ms"),
        "peak_current" => metric(maximum(s(g, idxs = m.drive.motor.i_s).u), "A"),
    )
    # Ten milliseconds late in the sag: the voltage, and its average over one switching
    # period. The smaller capacitors reach their largest deviation in this window
    c = findall(t -> 0.675 <= t < 0.685, h)[1:3:end]
    save_csv(
        name, ["time_ms", "deviation_V", "average_V"],
        [1000 .* (h[c] .- 0.35), d[middle[c]], mean[c]],
    )
    save_metrics(name, "SpoilerActuatorSagSwitching", inputs, metrics)
    return
end

"Save the laboratory test, with 500 µF as measured and with 1000 µF, which the analysis calls stable."
function save_rig()
    for (name, C_filter) in (("rig", 500.0e-6), ("rig_1000uF", 1000.0e-6))
        r = X.DriveTestRigTransient(; C_filter)
        s, m = r.sol, symbolic_container(r)
        g = 1.4:1.0e-3:2.299
        link = s(g, idxs = m.filter.v_link).u
        supply = s(g, idxs = m.filter.inductor.i).u
        after = findall(>(1.5), g)
        tail = findall(>(2.29 - 5 / 35), g)
        level = sum(link[tail]) / length(tail)
        y, t = link[after] .- level, g[after] .- 1.5
        turning = [
            j for j in 2:(length(y) - 1) if (y[j] - y[j - 1]) * (y[j + 1] - y[j]) < 0
        ]
        size = abs.(diff(y[turning])) ./ 2
        middle = (t[turning[1:(end - 1)]] .+ t[turning[2:end]]) ./ 2
        x, z = middle .- sum(middle) / length(middle), log.(max.(size, 1.0e-6))
        growth = sum(x .* z) / sum(x .^ 2)
        frequency = (length(turning) - 1) / 2 / (t[turning[end]] - t[turning[1]])
        before = findall(<(1.5), g)
        # Average over ten whole periods, because the current oscillates too
        whole = after[turning[end - 20]:(turning[end] - 1)]
        metrics = Dict(
            "frequency" => metric(frequency, "Hz"),
            "growth" => metric(growth, "1/s"),
            "first_swing" => metric(size[1], "V"),
            "last_swing" => metric(size[end], "V"),
            "supply_current_before" => metric(sum(supply[before]) / length(before), "A"),
            "supply_current_after" => metric(sum(supply[whole]) / length(whole), "A"),
        )
        save_csv(
            name, ["time_s", "link_change_V", "supply_A"],
            [collect(g) .- 1.5, link .- level, supply],
        )
        save_metrics(name, "DriveTestRig", (; C_filter), metrics)
    end
    return
end

mkpath(RUNS)
let group = ARGS[1]
    if group == "simulation"
        save_simulation()
    elseif group == "check"
        save_checks()
    elseif startswith(group, "margin_")
        save_margin(group)
    elseif haskey(SWITCHING_CASES, group)
        save_switching(group, SWITCHING_CASES[group])
    elseif group == "rig"
        save_rig()
    elseif startswith(group, "branch")
        _, kind, part = split(group, "_")
        foreach(C -> save_branch(kind, C), BRANCHES[part])
    else
        foreach(case -> save_stroke(case...), GROUPS[group])
    end
end
