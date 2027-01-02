module SwitchingTests

include("helpers.jl")

"Compute the average of a signal (1 µs steps) over each switching period of 50 µs."
averages(d) = [sum(@view d[(j - 25):(j + 24)]) / 50 for j in 26:(length(d) - 24)]

# The run ends while the motor accelerates. The saved runs `switching*` cover the whole
# stroke
@testset "The switching inverter moves the ram like the averaged one and adds the ripple" begin
    real, averaged = SpoilerActuatorSagSwitchingTransient(), RECOMMENDED(; stop = 0.09)
    s, m, a, n = real.sol, symbolic_container(real), averaged.sol, symbolic_container(averaged)
    @test successful_retcode(s)
    @test s(0.09, idxs = m.rate_mm_s) ≈ a(0.09, idxs = n.rate_mm_s) atol = 0.1
    @test s(0.09, idxs = m.x_mm) ≈ a(0.09, idxs = n.x_mm) atol = 0.01
    # The average over one switching period has the same limit as with the averaged inverter
    step = 1.0e-6
    d = s(0.06:step:0.09, idxs = m.link_deviation).u
    mean = averages(d)
    ripple = maximum(abs, d[26:(end - 24)] .- mean)
    @test maximum(abs, mean) < LIMIT
    @test 0.5 < ripple < LIMIT
    # The pattern turns with the rotor
    @test s(0.09, idxs = m.drive.inverter.theta) ≈ 5 * sum(s(0:1.0e-5:0.09, idxs = m.drive.motor.w).u) * 1.0e-5 rtol = 0.01
end

@testset "Only the recommended filter keeps the voltage with its ripple within the limit" begin
    # A short stroke, in which the sag starts early, reaches full speed and high power by
    # 0.06 s. Twice the inductance, capacitors 20 % low, and results that act one sample
    # later. The higher load brings the motor to its current limit, as in a whole stroke
    small = (C_filter = 20.0e-6, C_branch = 60.0e-6, Ts_outer = 5.0e-5)
    between = (C_filter = 64.0e-6, C_branch = 64.0e-6)
    recommended = (C_filter = 80.0e-6, C_branch = 160.0e-6)
    for (design, passes) in ((small, false), (between, false), (recommended, true))
        r = SpoilerActuatorSagSwitchingTransient(;
            stop = 0.1, x_start = 0.01, t_start = 0.005, t_sag = 0.03, air_load = 1.25, next_tick = true,
            L_filter = 600.0e-6, design...,
        )
        d = r.sol(0.06:1.0e-6:0.1, idxs = symbolic_container(r).link_deviation).u
        @test (maximum(abs, d) < LIMIT) == passes
    end
end

end
