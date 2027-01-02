module SagTests

include("helpers.jl")

const POLES, RS, LS = 5, 0.25, 0.225e-3
const PSI = 0.129 / (sqrt(3) * POLES)
const RATIO = 30872          # motor radians per metre of ram travel

"""
    rate_limit(V_link, i_q)

Compute the closing rate (mm/s) at which the motor needs all of the link voltage, without
field weakening. It solves the same steady d/q equations as the model, but separately.
"""
function rate_limit(V_link, i_q)
    lo, hi = 0.0, 5000.0
    for _ in 1:60
        w = (lo + hi) / 2
        v = hypot(POLES * w * LS * i_q, RS * i_q + POLES * w * PSI)
        v < 0.95 * V_link / sqrt(3) ? (lo = w) : (hi = w)
    end
    return 1000 * lo / RATIO
end

@testset "Sag to 200 V without field weakening" begin
    r = SAG(field_weakening = false, flux_assumed = 1.0, stop = 1.0)
    s, m = r.sol, symbolic_container(r)
    @test lowest_rate(r) < RATE
    v, i_q = s(0.6, idxs = [m.filter.v_link, m.drive.motor.i_q])
    @test s(0.6, idxs = m.rate_mm_s) ≈ rate_limit(v, abs(i_q)) rtol = 0.01
    @test abs(s[m.x_mm][end]) < 0.1
    # The inverter runs out of voltage, and the current passes its limit when the bus falls
    @test maximum(s[m.drive.inverter.use]) > 1
    @test maximum(s[m.drive.motor.i_s]) > 1.3 * 22.29
end

# Twice the filter inductance, and capacitors 20 % below their nominal value
const DOUBLE = (L_filter = 600.0e-6,)
const WORST = (; DOUBLE..., C_filter = 20.0e-6, C_branch = 60.0e-6)
# The outer controller sampled every 0.5 ms, and every 0.05 ms
const SLOW = (Ts_outer = 5.0e-4,)
const FAST_PERIOD = 5.0e-5

@testset "The recommended design in the sag" begin
    low = (; DOUBLE..., C_filter = 80.0e-6, C_branch = 160.0e-6)
    for (design, inputs) in ((RECOMMENDED, (;)), (RECOMMENDED, DOUBLE), (RECOMMENDED, low), (SAG, DOUBLE), (SAG, WORST))
        r = design(; inputs...)
        @test late_deviation(r) < LIMIT
        @test link_ok(r)
        @test ram_ok(r)
        # The reference is limited to 22.29 A, and the current may pass it by 10 %
        @test maximum(r.sol[symbolic_container(r).drive.motor.i_s]) < 1.1 * 22.29
    end
end

@testset "A filter on all uses of the link voltage" begin
    # It needs no new parts, but it fails when the bus falls
    r = PUBLISHED(;
        w_voltage = 600.0, V_drop = 70.0, field_weakening = true, flux_assumed = 1.03,
        stop = 0.45,
    )
    @test !link_ok(r)
    @test maximum(r.sol[symbolic_container(r).drive.motor.i_s]) > 2 * 22.29
end

@testset "The sag without a damping branch" begin
    sag = (V_drop = 70.0, field_weakening = true, flux_assumed = 1.03)
    # The fast controller alone doesn't make the published filter stable
    @test !link_ok(PUBLISHED(; sag..., DOUBLE..., Ts_outer = FAST_PERIOD))
    # Neither does the published remedy, a larger resistance, or a slower current loop
    @test !link_ok(PUBLISHED(; sag..., R_damping = 0.65, Ts_outer = FAST_PERIOD))
    @test !link_ok(PUBLISHED(; sag..., DOUBLE..., w_current = 2pi * 1000))
end

@testset "Field weakening and the input filter" begin
    # With twice the inductance, the damping branch is stable at 270 V, also with a slow
    # outer controller. In the sag, the link oscillates if field weakening runs in that slow
    # controller.
    steady = SAG(; DOUBLE..., SLOW..., V_drop = 0.0)
    @test link_ok(steady)
    @test late_deviation(steady) < LIMIT
    slow = SAG(; DOUBLE..., SLOW...)
    @test late_deviation(slow) > LIMIT
    @test !link_ok(slow)
    @test late_deviation(SAG(; DOUBLE..., SLOW..., field_weakening = false, stop = 1.0)) < LIMIT
end

@testset "The supply changes the result" begin
    # On an ideal bus, the same design is stable too. The generator bus moves while the
    # ideal one doesn't, so only the generator bus tests the drive with the impedance of its
    # source.
    ideal, real = SpoilerActuatorSagIdealBusTransient(; DOUBLE...), SAG(; DOUBLE...)
    bus(r) = r.sol(0.05:1.0e-5:0.34, idxs = symbolic_container(r).bus.v).u
    @test link_ok(ideal)
    @test lowest_rate(ideal) >= RATE
    @test maximum(bus(ideal)) - minimum(bus(ideal)) < 1.0e-6
    @test maximum(bus(real)) - minimum(bus(real)) > 1
    # With the slow controller at 1.5 times the inductance, only the ideal bus lets the link
    # oscillate
    slow = (; Ts_outer = 5.0e-4, L_filter = 450.0e-6)
    @test late_deviation(SAG(; slow...)) < LIMIT
    @test late_deviation(SpoilerActuatorSagIdealBusTransient(; slow...)) > LIMIT
end

@testset "The number of pole pairs is an assumption" begin
    # The link is stable with four and six pairs as well
    for (p, flux_assumed, fast_enough) in ((4.0, 1.03, false), (4.0, 1.0, true), (6.0, 1.03, true))
        r = RECOMMENDED(; DOUBLE..., p, flux_assumed, stop = 0.9)
        @test link_ok(r)
        # Four pairs need another flux setting to reach the rate
        @test ram_ok(r) == fast_enough
    end
end

end
