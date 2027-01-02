module CornerTests

include("helpers.jl")

# Twice the filter inductance, and capacitors 20 % below their nominal value
const DOUBLE = (L_filter = 600.0e-6,)
const WORST = (; DOUBLE..., C_filter = 20.0e-6, C_branch = 60.0e-6)
const LOW_FILTER = (C_filter = 80.0e-6, C_branch = 160.0e-6)
const SLOW = (Ts_outer = 5.0e-4,)

"Check the requirement for one run."
meets(r) = link_ok(r) && ram_ok(r)

# Most of these sags start between two samples of the controller
@testset "Sags at other times and from other bus voltages" begin
    for (V_bus, t_sag) in ((270.0, 0.1002), (270.0, 0.6902), (280.0, 0.1002), (280.0, 0.6911))
        for filter in (DOUBLE, (; DOUBLE..., LOW_FILTER...))
            @test meets(RECOMMENDED(; filter..., V_bus, V_drop = V_bus - 200, t_sag))
        end
    end
    # The bus reference falls in 0.2 ms instead of 1 ms
    @test meets(RECOMMENDED(; DOUBLE..., t_sag = 0.1002, t_edge = 0.2e-3))
end

@testset "Cold and hot motor" begin
    # Cold magnets are stronger, so the motor needs more voltage at the same speed
    for (T_motor, flux_error) in ((233.15, 0.0), (233.15, 0.02), (393.15, 0.0), (393.15, -0.02))
        @test meets(RECOMMENDED(; DOUBLE..., T_motor, flux_error, t_sag = 0.1002))
    end
end

# A motor with four pole pairs, capacitors 20 % low, 10 % more air load, and results that
# act one sample later
const ALL = (; p = 4.0, flux_assumed = 1.0, C_filter = 20.0e-6, C_branch = 60.0e-6, air_load = 1.1, next_tick = true)

@testset "The slow controller makes the link oscillate at the current limit of the motor" begin
    @test quiet(SAG(; SLOW..., L_filter = 450.0e-6))
    @test !quiet(SAG(; SLOW..., L_filter = 540.0e-6))
    # A limit 10 % higher isn't reached. Six pole pairs need less current, and reach the
    # limit only with more load
    @test !quiet(SAG(; SLOW..., L_filter = 900.0e-6))
    for L_filter in (600.0e-6, 900.0e-6), change in ((i_limit = 24.5,), (p = 6.0,))
        @test quiet(SAG(; SLOW..., L_filter, change...))
    end
    @test !quiet(SAG(; WORST..., SLOW..., p = 6.0, air_load = 1.4))
end

# 50 µF and a branch of 80 µF, 20 % low. This filter is sized for the ripple
const RIPPLE_SIZED = (; DOUBLE..., C_filter = 40.0e-6, C_branch = 64.0e-6)
const LOAD_AND_DELAY = (air_load = 1.1, next_tick = true)

@testset "A filter sized for the ripple passes the usual check and oscillates in the actuator" begin
    # With the generator, and on an ideal bus, which does not damp the filter
    for (check, actuator) in (
            (DampedFilterCheckTransient, RECOMMENDED),
            (DampedFilterCheckIdealBusTransient, SpoilerActuatorSagIdealBusTransient),
        )
        r = check(; RIPPLE_SIZED..., V_drop = 70.0)
        v = r.sol(0.055:1.0e-5:0.06, idxs = symbolic_container(r).filter.v_link).u
        @test maximum(v) - minimum(v) < 0.5
        sag(; change...) = actuator(; RIPPLE_SIZED..., LOAD_AND_DELAY..., Ts_outer = 2.5e-4, change...)
        @test !link_ok(sag())
        # The cause: the current limit and the computing delay
        @test quiet(sag(i_limit = 28.0))
        @test quiet(sag(next_tick = false))
        # The controller assumes 3 % more flux than nominal, which takes current
        @test quiet(sag(flux_assumed = 1.0))
        # The recommended capacitors, 20 % low
        @test meets(sag(; LOW_FILTER...))
    end
    # On an ideal bus, the nominal flux setting is not sufficient for a hot motor with less
    # flux. The recommended capacitors are
    hot = (T_motor = 393.15, flux_error = -0.02, flux_assumed = 1.0, Ts_outer = 2.5e-4)
    @test !link_ok(SpoilerActuatorSagIdealBusTransient(; RIPPLE_SIZED..., LOAD_AND_DELAY..., hot...))
    @test meets(SpoilerActuatorSagIdealBusTransient(; DOUBLE..., LOW_FILTER..., LOAD_AND_DELAY..., hot...))
    # Without the 3 % in reserve, a cold motor with more flux is too slow
    cold = (; DOUBLE..., LOW_FILTER..., LOAD_AND_DELAY..., T_motor = 233.15, flux_error = 0.02)
    @test ram_ok(RECOMMENDED(; cold...))
    @test !ram_ok(RECOMMENDED(; cold..., flux_assumed = 1.0))
    # Two capacitors of 60 µF pass the check only with the generator
    r = DampedFilterCheckIdealBusTransient(; DOUBLE..., C_filter = 48.0e-6, C_branch = 48.0e-6, V_drop = 70.0)
    v = r.sol(0.055:1.0e-5:0.06, idxs = symbolic_container(r).filter.v_link).u
    @test maximum(v) - minimum(v) > 100
end

@testset "With all tolerances, two designs are stable at four times the inductance" begin
    # With nominal parts, each of these changes is sufficient at inductances where the slow
    # controller fails
    for L_filter in (600.0e-6, 900.0e-6), change in ((C_branch = 150.0e-6,), (w_weakening = 4000.0,))
        @test quiet(SAG(; SLOW..., L_filter, change...))
    end
    L_filter = 1200.0e-6
    # The fast controller with the small filter, and the recommended design
    @test quiet(SAG(; ALL..., L_filter))
    @test quiet(RECOMMENDED(; ALL..., LOW_FILTER..., L_filter))
    for change in ((i_limit = 24.5,), (C_branch = 120.0e-6,), (w_weakening = 4000.0,), (Ts_outer = 2.5e-4,))
        @test !quiet(SAG(; ALL..., SLOW..., L_filter, change...))
    end
    # The requirement for the ram: with more air load and with the delay, and with both and
    # four pole pairs, which misses it
    @test meets(RECOMMENDED(; DOUBLE..., air_load = 1.1))
    @test meets(RECOMMENDED(; DOUBLE..., next_tick = true))
    # With the recommended filter, the slow controller is sufficient in each of these cases
    # too
    for change in ((air_load = 1.1,), (next_tick = true,))
        @test meets(RECOMMENDED(; DOUBLE..., SLOW..., change...))
    end
    @test !ram_ok(RECOMMENDED(; ALL..., LOW_FILTER..., L_filter = 600.0e-6))
end

end
