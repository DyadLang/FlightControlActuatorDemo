using FlightControlActuatorDemo.Examples
using Test
using DyadInterface: symbolic_container
using SciMLBase: successful_retcode

const PUBLISHED = SpoilerActuatorTransient
const DAMPED = SpoilerActuatorDampedFilterTransient
# The sag with the filter that passes the usual check and a controller at 0.05 ms, and with
# the recommended design
const SAG = SpoilerActuatorSagTransient
const RECOMMENDED = SpoilerActuatorRecommendedTransient
# The largest ripple amplitude that MIL-STD-704F allows on a 270 V bus, applied to the link
const LIMIT = 6.0
# The lowest rate allowed (mm/s): 95 % of the published limit
const RATE = 0.95 * 57.66
const ACCELERATING = (0.05, 0.09)
const SAG_START = (0.35, 0.45)
const LATE_START = 0.55
# No transient of the link may last longer (ms) or go further from the bus (V). In
# MIL-STD-704F, a normal transient may hold the bus at 200 V for 10 ms, and it may reach 60
# V above nominal
const SHORT = 10.0
const PEAK = 60.0

"""
    deviation(r, window)

Find the largest difference (V) between the link and the bus in a time window.
"""
deviation(r, window) = maximum(abs, deviations(r, window))
deviations(r, (start, stop)) =
    r.sol(start:1.0e-5:stop, idxs = symbolic_container(r).link_deviation).u

"Find the time (s) at which the position loop starts to slow the ram: at `v_max / w_pos` = 1.42 mm."
function slowing(r)
    k = findfirst(<(1.42), r.sol[symbolic_container(r).x_mm])
    return k === nothing ? r.sol.t[end] : r.sol.t[k]
end

"Find the largest difference (V) late in the stroke, before the ram slows down."
late_deviation(r) = deviation(r, (LATE_START, slowing(r)))

"""
    longest_outside(r)

Find the longest time (ms) from the first to the last instant of a transient in which the link is
more than `LIMIT` from the bus. A transient ends after 5 ms within the limit, which is longer than a
period of any oscillation of the filter.
"""
function longest_outside(r)
    k = findall(d -> abs(d) > LIMIT, deviations(r, (0.05, r.sol.t[end])))
    longest, first = 0, 0
    for i in eachindex(k)
        (i == 1 || k[i] - k[i - 1] > 500) && (first = k[i])
        longest = max(longest, k[i] - first)
    end
    return 0.01 * longest
end

"Check the requirement for the link over the whole run."
link_ok(r) = longest_outside(r) < SHORT && deviation(r, (0.05, r.sol.t[end])) < PEAK

"Check that the link stays within the limit late in the stroke too, when an oscillation has little time left."
quiet(r) = link_ok(r) && late_deviation(r) <= LIMIT

"Find the lowest closing rate (mm/s), from the acceleration until the ram slows down."
lowest_rate(r) =
    minimum(r.sol(0.09:1.0e-4:slowing(r), idxs = symbolic_container(r).rate_mm_s).u)

"Find how long (ms) the ram is below the lowest rate allowed, in the same part of the stroke."
time_too_slow(r) =
    0.1 * count(<(RATE), r.sol(0.09:1.0e-4:slowing(r), idxs = symbolic_container(r).rate_mm_s).u)

"Check that the ram is too slow only in a short transient."
ram_ok(r) = time_too_slow(r) < SHORT
