module LinkTests

include("helpers.jl")

@testset "Five designs while the motor accelerates" begin
    accelerate(analysis; inputs...) =
        deviation(analysis(; stop = 0.1, inputs...), ACCELERATING)
    slow = 2pi * 1000
    run(analysis; inputs...) = analysis(; stop = 0.12, inputs...)
    # The published filter oscillates, clearly so with twice the inductance
    @test !link_ok(run(PUBLISHED; L_filter = 600.0e-6))
    # Changes without a second capacitor. `test_sag.jl` has two more
    @test accelerate(PUBLISHED; w_current = slow, L_filter = 600.0e-6) > LIMIT
    @test !link_ok(run(PUBLISHED; R_damping = 0.65))
    # The damping branch meets the limit over the range of steady bus voltages
    for V_bus in (250.0, 270.0, 280.0)
        @test accelerate(DAMPED; V_bus) < LIMIT
    end
    # Twice the inductance halves the power at which the filter becomes unstable
    @test accelerate(DAMPED; L_filter = 600.0e-6) < LIMIT
    # Capacitors 20 % below their nominal value
    @test accelerate(DAMPED; C_filter = 20.0e-6, C_branch = 60.0e-6) < LIMIT
    # A branch that is too small
    @test accelerate(DAMPED; C_branch = 25.0e-6) > LIMIT
end

@testset "The usual check with a constant-power load" begin
    # The load steps at 30 ms. What is left 25 ms later shows whether the filter is stable
    function remaining(analysis; inputs...)
        r = analysis(; inputs...)
        v = r.sol(0.055:1.0e-6:0.06, idxs = symbolic_container(r).filter.v_link).u
        return maximum(v) - minimum(v)
    end
    for V_drop in (0.0, 70.0)
        @test remaining(PublishedFilterCheckTransient; V_drop) > 50
        # The damping branch passes, also with twice the inductance
        @test remaining(DampedFilterCheckTransient; V_drop, L_filter = 600.0e-6) < 0.1
    end
end

@testset "Closing stroke at 270 V" begin
    r = DAMPED()
    s, m = r.sol, symbolic_container(r)
    @test successful_retcode(s)
    @test lowest_rate(r) >= RATE
    @test abs(s[m.x_mm][end]) < 0.1
    # The published deflection of the attachment under the air load is 0.4 degrees
    @test s[m.spoiler.delta_deg][end] ≈ 0.4 atol = 0.1
    # The motor never needs more voltage than the inverter has at 270 V
    @test 0.9 < maximum(s[m.drive.inverter.use]) < 1
    # The link also stays within the limit when the ram stops
    @test longest_outside(r) == 0
    # Steady link voltage by hand: 270 V at the rectifier less the drop across the cable and
    # the two series resistances of the filter
    link, current = s(0.6, idxs = m.filter.v_link), s(0.6, idxs = m.filter.inductor.i)
    @test link ≈ 270 - (0.0113 + 0.12 + 0.1) * current atol = 0.2
    # Steady generator current by hand, from the power that the rectifier supplies at 270 V
    i_d = s(0.6, idxs = m.bus.rectifier.i_d)
    @test 1.5 * (200 - 0.01 * i_d) * i_d ≈ 270 * current rtol = 0.01
end

@testset "The ram stops with twice the filter inductance" begin
    # The current falls so fast that the inductance alone changes the voltage by more than
    # the limit, for a short time.
    r = DAMPED(L_filter = 600.0e-6)
    @test 0 < longest_outside(r) < SHORT
end

end
