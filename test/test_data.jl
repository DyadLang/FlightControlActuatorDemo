module DataTests

# Compares the model with published and measured results. data/SOURCES.md has the sources.
include("helpers.jl")

"Read a two-column CSV file with one header line."
read_points(file) =
    [parse.(Float64, split(l, ",")) for l in readlines(joinpath(@__DIR__, "..", "data", file))[2:end]]

"Find the frequency, the growth rate and the first swing from the peaks of an oscillation."
function oscillation(t, v)
    swing, middle = abs.(diff(v)) ./ 2, (t[1:(end - 1)] .+ t[2:end]) ./ 2
    x, z = middle .- sum(middle) / length(middle), log.(swing)
    return (;
        frequency = (length(t) - 1) / 2 / (t[end] - t[1]),
        growth = sum(x .* z) / sum(x .^ 2), first_swing = swing[1],
    )
end

@testset "Published simulation of the spoiler actuator" begin
    r = PublishedActuatorTransient()
    s, m = r.sol, symbolic_container(r)
    t = s.t .- 0.005       # the published time axis starts at the command
    k = findall(x -> 0.01 <= x < 0.021, t)
    link = s[m.filter.v_link][k]
    # Read from the published plot: 145 V to 385 V
    @test minimum(link) ≈ 145 atol = 15
    @test maximum(link) ≈ 385 atol = 15
    # Full speed after about 21 ms, and no oscillation afterwards
    @test 18 < 1000 * t[findfirst(>(1700), s[m.motor.rotor.w])] < 23
    late = s[m.filter.v_link][t .> 0.032]
    @test maximum(late) - minimum(late) < 10
end

@testset "Published simulation with the generator and the rectifier" begin
    # Ranges read from figure 4.36 of the source. Nothing in the model was tuned to match
    # them
    r = PublishedActuatorGeneratorBusTransient()
    s, m = r.sol, symbolic_container(r)
    k = findall(x -> 0.01 <= x - 0.005 < 0.03, s.t)
    for (signal, low, high, atol) in (
            (m.filter.v_link, 214, 350, 15), (m.bus.v, 266, 282, 2), (m.filter.inductor.i, -20, 30, 5),
        )
        @test minimum(s[signal][k]) ≈ low atol = atol
        @test maximum(s[signal][k]) ≈ high atol = atol
    end
    # The published remedy, a larger series resistance, from figure 4.41
    r = PublishedActuatorGeneratorBusTransient(R_damping = 0.65)
    s, m = r.sol, symbolic_container(r)
    k = findall(x -> 0.01 <= x - 0.005 < 0.03, s.t)
    @test minimum(s[m.filter.v_link][k]) ≈ 255 atol = 5
    @test maximum(s[m.filter.v_link][k]) ≈ 300 atol = 5
    @test maximum(s[m.bus.v][k]) ≈ 279 atol = 2
end

@testset "Measured oscillation of a drive behind an LC filter" begin
    points = read_points("measured_link_oscillation.csv")
    measured = oscillation(first.(points), last.(points))

    r = DriveTestRigTransient()
    g = 1.52:5.0e-4:2.29
    y = r.sol(g, idxs = symbolic_container(r).filter.v_link).u
    turning = [j for j in 2:(length(y) - 1) if (y[j] - y[j - 1]) * (y[j + 1] - y[j]) < 0]
    model = oscillation(g[turning], y[turning])
    @test model.frequency ≈ measured.frequency rtol = 0.12
    # Both grow, at a similar rate. The simulated swings are larger, which is a known
    # difference
    @test model.growth ≈ measured.growth atol = 0.5
    @test model.first_swing > measured.first_swing

    # The published analysis predicts that 1000 µF is stable
    r = DriveTestRigTransient(C_filter = 1000.0e-6)
    late = r.sol(2.1:5.0e-4:2.29, idxs = symbolic_container(r).filter.v_link).u
    @test maximum(late) - minimum(late) < 0.5
end

end
