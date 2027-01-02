module PartTests

using FlightControlActuatorDemo.Examples
using FlightControlActuatorDemo.Tests
using Test
using DyadInterface: symbolic_container

@testset "The dead time takes the calculated voltage from the motor, and the duty cycles are held" begin
    for t_dead in (0.0, 1.0e-6)
        r = InverterDeadTimeTransient(; t_dead)
        m = symbolic_container(r)
        # Averages over the last four electrical periods, at 5000 rad/s
        g = range(stop = 0.012, step = 1.0e-7, length = round(Int, 4 * 2pi / 5000 / 1.0e-7))
        average(x) = sum(r.sol(g, idxs = x).u) / length(g)
        i_d, i_q = average(m.motor.i_d), average(m.motor.i_q)
        lost_d, lost_q = -0.05625 * 200 - average(m.inverter.port.v_d), 0.385 * 200 - average(m.inverter.port.v_q)
        # The loss has the direction of the current
        loss = (lost_d * i_d + lost_q * i_q) / hypot(i_d, i_q)
        @test loss ≈ 4 / pi * t_dead * 20.0e3 * 200 atol = 0.15
        # Two times in one hold of 25 µs, and one in the next
        first, last, next = r.sol([0.008001, 0.008024, 0.008026], idxs = m.inverter.u_a).u
        @test first ≈ last atol = 1.0e-6
        @test abs(next - last) > 0.01
    end
end

@testset "The controller reacts at the next sample, or one sample later" begin
    for next_tick in (false, true)
        r = ControllerSamplingTransient(; next_tick)
        m = symbolic_container(r)
        # The voltage falls at 1.1 ms, and the controller samples every 0.5 ms
        reaction = next_tick ? 2.0e-3 : 1.5e-3
        before, after = r.sol([reaction - 2.0e-5, reaction + 2.0e-5], idxs = m.controller.i_d_ref).u
        @test abs(before) < 1.0e-3
        @test after < -5
    end
end

@testset "The regulator holds the bus, apart from the drop in the cable" begin
    r = SupplyRegulationTransient()
    m = symbolic_container(r)
    v = r.sol(0.1, idxs = m.bus.v)
    # The load takes 5 % more power after its step
    current = 1.05 * 4600 / v
    @test v ≈ 270 - 0.0113 * current atol = 0.02
    # The step of 230 W makes the bus move, as a source without impedance would not
    moving = r.sol(0.0302:1.0e-5:0.04, idxs = m.bus.v).u
    @test 0.02 < v - minimum(moving) < 6
end

@testset "The model shows if a design misses the requirement" begin
    outside(; settings...) = begin
        r = SagRequirementTransient(; settings...)
        m = symbolic_container(r)
        r.sol(0.8, idxs = [m.t_link_outside, m.t_ram_slow, m.x_mm])
    end
    link, ram, position = outside()
    @test link < 1.0e-3
    @test ram < 1.0e-2
    @test position ≈ 0 atol = 0.1
    # The damped filter with a slow controller also closes the spoiler, but the link oscillates
    link, ram, position = outside(Ts_outer = 5.0e-4, C_filter = 25.0e-6, C_branch = 75.0e-6)
    @test link > 3.0e-3
    @test position ≈ 0 atol = 0.1
    # With a low current limit, the ram is too slow
    _, ram, _ = outside(i_limit = 20.0)
    @test ram > 1.0e-2
end

@testset "Each analysis of the recommended design has the same capacitors and sample period" begin
    analyses = (
        SpoilerActuatorRecommendedTransient(stop = 0.082),
        SpoilerActuatorSagSwitchingTransient(stop = 0.082),
        SagRequirementTransient(stop = 0.082),
    )
    designs = map(analyses) do r
        m = symbolic_container(r)
        # After the acceleration, the current reference changes at each sample
        reference = r.sol(0.08001:2.0e-6:0.08101, idxs = m.controller.i_q_ref).u
        samples = count(!iszero, diff(reference))
        (r.sol.ps[m.C_filter], r.sol.ps[m.C_branch], r.sol.ps[m.R_branch], samples)
    end
    @test designs[1] == (100.0e-6, 200.0e-6, 2.0, 4)
    @test designs[2] == designs[1]
    @test designs[3] == designs[1]
end

end
