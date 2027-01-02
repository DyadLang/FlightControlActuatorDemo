"""Collects runs/*.metrics.json in runs/run_record.json and checks the acceptance numbers.

    python3 scripts/run_record.py model_hash [--tests-passed]

The hash identifies the Dyad source that the runs came from. Pass --tests-passed only after every
test group passed on that source. Without it, an earlier pass counts only if the hash is the same.

It also writes the curves that combine several runs: the size of the damping branch and the measured
oscillation. Needs only the Python standard library. Run every group of scripts/save_runs.jl first.
"""
import csv, datetime, itertools, json, math, pathlib, platform, re, sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
RUNS = ROOT / "runs"
SIZES = [25, 40, 50, 75, 100, 125, 150, 200]
KINDS = ["accel", "accel2L", "sag2L", "slow2L"]
RESISTANCES = [1.0, 1.5, 2.0, 3.0]
# The filter sized for the ripple, and the recommended one, on an ideal bus
IDEAL_BUS = ["ripple_sized_ideal", "ripple_sized_ideal_higher_limit", "ripple_sized_ideal_no_delay", "ripple_sized_ideal_nominal_load", "ripple_sized_ideal_published_L", "recommended_all_ideal"]
# The flux that the controllers assume: the nominal value, and 3 % more in the other runs
FLUX = ["ripple_sized_nominal_flux", "ripple_sized_flux_2_percent", "ripple_sized_ideal_nominal_flux", "ripple_sized_ideal_nominal_flux_hot", "recommended_all_ideal_nominal_flux_hot", "recommended_all_ideal_hot", "recommended_all_nominal_flux",
        "recommended_all_cold_high_flux", "recommended_all_nominal_flux_cold_high_flux"]
FLUX_SWITCHING = ["switching_all_50_80uF_nominal_flux", "switching_all_50_80uF_nominal_flux_no_dead_time", "recommended_switching_all_nominal_flux", "recommended_switching_all_cold_high_flux", "recommended_switching_all_cold_high_flux_no_dead_time", "recommended_switching_all_nominal_flux_cold_high_flux"]
# Sags to other voltages than 200 V
DEPTHS = ["ripple_sized_ideal_205V", "ripple_sized_ideal_207_5V", "ripple_sized_all_207_5V", "ripple_sized_all_205V", "ripple_sized_all_202_5V", "ripple_sized_all_195V", "recommended_all_195V", "recommended_all_190V", "recommended_2L_195V", "recommended_2L_190V"]
STROKES = ["published", "damped", "damped_2L", "sag_published", "voltage_filter_sag", "sag_no_weakening", "sag", "sag_2L", "sag_2L_low_C", "cause_270V", "cause_slow", "cause_no_weakening", "cause_half", "cause_quarter", "cause_higher_limit", "cause_slow_ideal", "cause_slow_202_5V", "cause_flux_2_percent", "cause_nominal_flux", "cause_load_98_percent", "cause_load_97_percent", "cause_sensor_2kHz", "cause_sensor_2kHz_load", "larger", "larger_late", "larger_cold", "larger_200uF_cold", "filtered", "filtered_late", "filtered_cold", "filtered_1000_late", "slow_nominal", "slow_nominal_late", "slow_nominal_cold", "recommended", "recommended_2L", "recommended_2L_low_C", "recommended_filter_slow", "ripple_sized_all", "ripple_sized_nominal_load", "ripple_sized_higher_limit", "ripple_sized_fast", "ripple_sized_no_delay", "recommended_all", *IDEAL_BUS, *FLUX, *DEPTHS, "low_motor_L", "low_motor_L_all", "recommended_sensor_2kHz_all",
           "no_branch_fast", "no_branch_resistor", "no_branch_slow_loop", "sag_at_60ms", "sag_at_100ms", "sag_at_600ms", "sag_at_690ms", "sag_280V_at_100ms", "sag_280V_at_690ms", "sag_250V_at_100ms",
           "fast_sag_at_100ms", "fast_sag_at_690ms", "cold", "hot", "cold_high_flux", "cold_high_flux_nominal_setting", "hot_low_flux", "flux_5_percent_high", "sag_3_pole_pairs", "sag_4_pole_pairs", "sag_4_pole_pairs_tuned", "sag_6_pole_pairs",
           "sag_ideal", "sag_ideal_2L", "generated_c"]
CHECKED = [f"check_{f}_{v}V{size}" for f in ("published", "damped") for v in (270, 200) for size in ("", "_2L")]
# The slow controller, the changes and the recommended design, each under the same five
# conditions. "worst" is four pole pairs with capacitors 20 % low, "load" is 10 % more air
# load, "delay" is one sample of computing delay, and "all" combines them
DESIGNS = ["slow", "filter", "current", "capacitor", "half", "fast", "recommended_slow", "recommended"]
# An inverter that switches. Each case "all" runs with a dead time of 1 µs, and without one
BOTH = ("", "_no_dead_time")
POLES = ("_4_pole_pairs", "_6_pole_pairs")
SWITCHING = ["recommended_switching", "recommended_switching_all_slow", *[f"recommended_switching_all{c}{d}" for c in ("", "_569", "_569_hot", "_565_hot", "_573_cold", *POLES) for d in BOTH]]
# The filter that passes the usual check, with the controller at 0.05 ms, and capacitors
# between the two designs
SMALL = ["switching", "switching_all_no_dead_time", *[f"switching_all{c}" for c in ("", "_569", *POLES)]]
# The smaller filters with a controller at 0.05 ms
FASTER = [f"switching_all_{c}" for c in ("50_80uF_fast", "50_80uF_fast_no_dead_time", "60_60uF_fast", "60_60uF_fast_no_dead_time", "60_60uF_fast_569")]
BETWEEN = [f"switching_all_{c}uF{d}" for c in ("50_80", "60_120", "60_180", "80_80", "80_160", "80_240", "100_100", "100_300") for d in BOTH]
CONDITIONS = ["", "_worst", "_load", "_delay", "_all"]
MARGINS = [*[f"margin_{d}{c}" for d in DESIGNS for c in CONDITIONS],
           "margin_recommended_all_cold", "margin_recommended_all_ideal", "margin_fast_all_ideal", "margin_100_100uF_all_ideal", "margin_50_80uF", "margin_50_80uF_ideal",
           *[f"margin_{m}" for m in ("check", "check_2500W", "check_50uF", "check_60uF", "check_75uF", "check_recommended", "check_recommended_low_C", "check_60_60uF", "check_50_80uF", "check_ideal", "check_75uF_ideal", "check_50_80uF_ideal", "check_60_60uF_ideal", "check_recommended_low_C_ideal", "6_pole_pairs", "6_pole_pairs_load", "flux", "speed", "speed_load")]]
OTHERS = [*FASTER, *FLUX_SWITCHING, *CHECKED, *MARGINS, "published_250", "published_2L", "slow_loop_2L", "series_resistor", "series_resistor_2L", "voltage_filter_2L", "damped_250", "damped_280", "damped_low_C", "switching_slow", "switching_slow_no_dead_time", *SMALL, *BETWEEN, *SWITCHING,
          "simulation", "simulation_fix", "simulation_bus", "simulation_bus_fix", "rig", "rig_1000uF"]
# The rate is 95 % of the published limit of 57.66 mm/s
LINK, RATE = 6.0, 0.95 * 57.66     # V, mm/s
# A transient of the link may last 10 ms and reach 60 V from the bus. In MIL-STD-704F, a
# normal transient may hold the bus at 200 V for 10 ms, and it may reach 330 V, which is 60
# V above nominal. The ram may also be too slow for 10 ms
SHORT, PEAK = 10.0, 60.0     # ms, V
# The current reference is limited to 22.29 A. Our choice: the current may pass it by 10 %
CURRENT = 22.29 * 1.1     # A
TIMES = ["sag_at_60ms", "sag_at_100ms", "sag_at_600ms", "sag_at_690ms", "sag_280V_at_100ms", "sag_280V_at_690ms", "sag_250V_at_100ms", "fast_sag_at_100ms", "fast_sag_at_690ms"]
MOTORS = ["cold", "hot", "cold_high_flux", "hot_low_flux", "sag_4_pole_pairs_tuned", "sag_6_pole_pairs"]
SAGS = ["recommended", "recommended_2L", "recommended_2L_low_C", "recommended_all", "low_motor_L", "recommended_sensor_2kHz_all", "generated_c", *TIMES, *MOTORS]
STEADY = ["recommended", "recommended_2L", "recommended_2L_low_C", "generated_c"]
# The filter that passes the usual check: with the slow controller at 270 V, and with the
# fast one in the sag
SMALLER = ["damped", "damped_2L", "sag", "sag_2L", "sag_2L_low_C"]
# Ranges of the published simulation, read from its plots, with the tolerance of the reading
# and the model
PUBLISHED = {"simulation": {"lowest_link": (145, 15), "highest_link": (385, 15)},
             "simulation_bus": {"lowest_link": (214, 15), "highest_link": (350, 15), "lowest_bus": (266, 2), "highest_bus": (282, 2), "highest_current": (30, 5)},
             "simulation_bus_fix": {"lowest_link": (255, 5), "highest_link": (300, 5), "highest_bus": (279, 2)}}
CHECKS = {
    "the recommended design meets the requirement": [
        *[(r, "accel_deviation", "<=", LINK) for r in STEADY],
        *[(r, "late_deviation", "<=", LINK) for r in STEADY + MOTORS],
        *[(r, k, "<=", v) for r in SAGS for k, v in (("longest_outside", SHORT), ("stroke_deviation", PEAK), ("peak_current", CURRENT))],
        *[(r, "time_too_slow", "<=", SHORT) for r in SAGS],
    ],
    "the filter that passes the usual check, with an averaged inverter": [
        *[(r, "accel_deviation", "<=", LINK) for r in [*SMALLER, "damped_250", "damped_280", "damped_low_C"]],
        *[(r, k, op, v) for r in SMALLER for k, op, v in (("late_deviation", "<=", LINK), ("longest_outside", "<=", SHORT), ("stroke_deviation", "<=", PEAK), ("peak_current", "<=", CURRENT), ("time_too_slow", "<=", SHORT))],
    ],
    "the other designs don't meet it": [
        *[(r, "longest_outside", ">", SHORT) for r in ("published_2L", "sag_published", "series_resistor", "series_resistor_2L", "no_branch_fast", "no_branch_resistor", "no_branch_slow_loop")],
        ("voltage_filter_sag", "stroke_deviation", ">", PEAK), ("sag_no_weakening", "time_too_slow", ">", SHORT),
    ],
    "the cause of the second oscillation": [
        ("cause_slow_ideal", "late_ripple", ">", 1),
        # With the slow outer controller, the filter is stable in the whole stroke at 270 V
        ("cause_270V", "late_deviation", "<=", LINK), ("cause_270V", "longest_outside", "<=", SHORT), ("cause_270V", "stroke_deviation", "<=", PEAK),
        # The case is close to its limit: 3 % less air load removes the oscillation
        ("cause_load_98_percent", "longest_outside", "<=", SHORT), ("cause_load_97_percent", "late_ripple", "<=", 1),
        # Less assumed flux or a slower voltage sensor removes the oscillation at this
        # inductance, and more air load brings it back
        ("cause_flux_2_percent", "late_ripple", "<=", 1), ("cause_nominal_flux", "late_ripple", "<=", 1), ("cause_nominal_flux", "late_peak_current", "<", 22.29), ("cause_sensor_2kHz", "longest_outside", "<=", SHORT), ("cause_sensor_2kHz_load", "longest_outside", ">", SHORT),
        # The oscillation starts after the motor reaches its current limit. With a limit
        # that it doesn't reach, there is none
        ("cause_slow", "limit_to_oscillation", ">", 0), ("cause_higher_limit", "late_peak_current", "<", 24.5), ("cause_higher_limit", "late_ripple", "<=", 1), ("cause_higher_limit", "longest_outside", "<=", SHORT),
        # The frequency is half the sample rate of 2 kHz for each inductance that
        # oscillates. So the controller sets it, not the filter
        ("margin_slow", "band_lowest_frequency", ">=", 990), ("margin_slow", "band_highest_frequency", "<=", 1010),
        # It also needs field weakening in a slow controller
        ("cause_slow", "longest_outside", ">", SHORT), ("cause_no_weakening", "longest_outside", "<=", SHORT), ("sag_2L", "longest_outside", "<=", SHORT),
        # A shorter sample period, a larger branch or a filter on the voltage removes it
        *[(r, "longest_outside", "<=", SHORT) for r in ("cause_half", "larger", "filtered")],
        # With the nominal inductance, the slow controller is stable
        ("slow_nominal", "longest_outside", "<=", SHORT),
    ],
    # The scans go from 1 to 4 times the published inductance, and some go further
    # 50 µF and a branch of 80 µF, 20 % low, pass the usual check with both supplies. With
    # a fast controller, the voltage drop and the ripple are below the limit. With the
    # controller of the recommended design, the link oscillates
    "a filter sized for the ripple": [
        *[(f"margin_check_50_80uF{b}", "tolerated_inductance", ">=", 2) for b in ("", "_ideal")],
        *[(f"switching_all_50_80uF_fast{d}", k, "<=", v) for d in BOTH for k, v in (("instantaneous_deviation", LINK), ("instantaneous_outside", SHORT))],
        *[(r, k, ">", v) for r in ("ripple_sized_all", "ripple_sized_ideal") for k, v in (("longest_outside", SHORT), ("late_deviation", LINK), ("late_ripple", LINK))],
        *[(f"switching_all_50_80uF{d}", k, ">", v) for d in BOTH for k, v in (("instantaneous_deviation", LINK), ("longest_outside", SHORT))],
        *[(f"margin_50_80uF{b}", k, op, v) for b in ("", "_ideal") for k, op, v in (("smallest_unstable", "<=", 2), ("largest_oscillation", ">", LINK))],
        # The cause is the same with both supplies: the current limit and the delay
        *[(r, k, "<=", v) for r in ("ripple_sized_higher_limit", "ripple_sized_fast", "ripple_sized_no_delay", "ripple_sized_ideal_higher_limit", "ripple_sized_ideal_no_delay") for k, v in (("longest_outside", SHORT), ("late_ripple", 1))],
        # Two capacitors of 60 µF pass the check only with the generator, which adds damping
        ("margin_50_80uF_ideal", "smallest_unstable", "<=", 1), ("margin_check_60_60uF", "tolerated_inductance", ">=", 2), ("margin_check_60_60uF_ideal", "tolerated_inductance", "<", 2),
        # With a controller at 0.05 ms, they meet the limit, but without a margin
        *[(r, k, op, v) for r in ("switching_all_60_60uF_fast", "switching_all_60_60uF_fast_no_dead_time") for k, op, v in (("instantaneous_deviation", "<=", LINK), ("time_too_slow", "<=", SHORT))],
    ],
    # The controllers assume 3 % more flux than nominal. With the nominal value, the filter
    # sized for the ripple is stable, except on an ideal bus with a hot motor and less flux.
    # But a cold motor with more flux is then too slow. The recommended filter accepts both
    "the flux setting": [
        *[(f"ripple_sized_{b}nominal_flux", "late_ripple", "<=", 1) for b in ("", "ideal_")], ("ripple_sized_flux_2_percent", "longest_outside", ">", SHORT),
        ("ripple_sized_ideal_nominal_flux_hot", "longest_outside", ">", SHORT), ("ripple_sized_ideal_nominal_flux_hot", "late_ripple", ">", LINK),
        *[(r, k, "<=", v) for r in FLUX if r.startswith("recommended") for k, v in (("longest_outside", SHORT), ("late_ripple", 1))],
        ("recommended_all_cold_high_flux", "time_too_slow", "<=", SHORT), ("recommended_all_nominal_flux_cold_high_flux", "time_too_slow", ">", SHORT), ("recommended_all_ideal_hot", "time_too_slow", ">", SHORT),
        # With the switching inverter, the nominal value keeps this filter within the limit. The
        # recommended link is within it with both values, but a dead time of 1 µs makes a cold ram too slow
        *[(r, "instantaneous_deviation", "<=", LINK) for r in FLUX_SWITCHING],
        ("recommended_switching_all_cold_high_flux", "time_too_slow", ">", SHORT), ("recommended_switching_all_nominal_flux_cold_high_flux", "time_too_slow", ">", SHORT),
        # On an ideal bus, the published inductance is sufficient for the oscillation. The
        # filter then passes the check and has an impedance margin of 6 dB
        ("margin_check_50_80uF_ideal", "impedance_margin_1L", ">=", 6), ("margin_check_50_80uF_ideal", "impedance_margin_2L", "<", 6), ("margin_check_recommended_low_C_ideal", "impedance_margin_2L", ">=", 6),
        ("ripple_sized_ideal_published_L", "longest_outside", ">", SHORT), ("ripple_sized_ideal_published_L", "late_ripple", ">", LINK),
    ],
    # The sag to 200 V is a choice. Just above it, the oscillation disappears. Below it, the
    # recommended link stays stable, and the ram becomes too slow
    "the depth of the sag": [
        ("cause_slow_202_5V", "late_ripple", "<=", 1), ("ripple_sized_all_205V", "late_ripple", "<=", 1), ("ripple_sized_ideal_205V", "late_ripple", ">", 1), ("ripple_sized_ideal_207_5V", "late_ripple", "<=", 1), ("ripple_sized_all_195V", "longest_outside", ">", SHORT),
        *[(r, k, op, v) for r in ("recommended_all_195V", "recommended_all_190V", "recommended_2L_195V", "recommended_2L_190V", "recommended_all_ideal") for k, op, v in (("longest_outside", "<=", SHORT), ("late_ripple", "<=", 1))],
        ("recommended_2L_195V", "time_too_slow", "<=", SHORT), ("recommended_all_195V", "time_too_slow", ">", SHORT), ("recommended_2L_190V", "time_too_slow", ">", SHORT),
    ],
    "the oscillation that remains for different inductances": [
        *[(f"margin_{m}", "tolerated_inductance", ">=", 4) for m in ("check", "check_2500W", "check_recommended", *DESIGNS[1:])],
        # With capacitors 20 % low, the branch of 75 µF and the recommended filter pass the
        # check at 3 times the inductance, and smaller branches don't
        *[(f"margin_check_{m}", "tolerated_inductance", ">=", 3) for m in ("75uF", "recommended_low_C", "recommended_low_C_ideal")], ("margin_check_ideal", "tolerated_inductance", ">=", 2), ("margin_check_75uF_ideal", "tolerated_inductance", ">=", 2), *[(f"margin_check_{m}", "tolerated_inductance", "<", 3) for m in ("60uF", "50uF")],
        # A fast controller or the recommended filter is stable under all conditions. Each
        # other design fails in the combined case
        *[(f"margin_{d}{c}", k, "<=", v) for d in ("fast", "recommended") for c in CONDITIONS[1:] for k, v in (("largest_oscillation", 1), ("longest_outside", SHORT))],
        *[(f"margin_{d}_all", k, ">", v) for d in DESIGNS[:5] for k, v in (("largest_oscillation", 1), ("longest_outside", SHORT))],
        # The same on an ideal bus, and with a cold motor that has 2 % more flux
        *[(f"margin_{m}", k, "<=", v) for m in ("recommended_all_cold", "recommended_all_ideal") for k, v in (("largest_oscillation", 1), ("longest_outside", SHORT))],
        # The small filter with the controller at 0.05 ms is stable there up to three times
        # the inductance
        ("margin_fast_all_ideal", "tolerated_inductance", ">=", 3), ("margin_fast_all_ideal", "longest_outside", ">", SHORT),
        # The larger capacitors with the controller at 0.5 ms oscillate a little with all
        # tolerances
        ("margin_recommended_slow_all", "largest_oscillation", ">", 1), *[(f"margin_recommended_slow{c}", "longest_outside", "<=", SHORT) for c in CONDITIONS[1:]],
        # Up to twice the inductance, a branch of 150 µF meets the limit of the link too
        ("margin_capacitor_all", "longest_outside_2L", "<=", SHORT),
        # These designs meet the whole requirement in each single condition. With the
        # recommended filter, 0.5 ms is sufficient too
        *[(f"margin_{d}{c}", k, "<=", SHORT) for d in ("fast", "recommended", "recommended_slow") for c in CONDITIONS[:-1] for k in ("longest_outside_2L", "time_too_slow_2L")],
        ("margin_slow", "largest_oscillation", ">", 1), ("margin_slow_delay", "largest_oscillation", ">", 1), ("margin_half_delay", "largest_oscillation", ">", 1),
        # Six pole pairs need less current, and reach the limit only with more air load
        ("margin_6_pole_pairs", "largest_oscillation", "<=", 1), ("margin_6_pole_pairs_load", "largest_oscillation", ">", 1),
    ],
    "the usual check doesn't show the second oscillation": [
        *[(r, "remaining_swing", "<=", 0.1) if "damped" in r else (r, "remaining_swing", ">", 50) for r in CHECKED],
    ],
    # Here, the requirement applies to the voltage with its ripple. The switching pattern
    # turns with the rotor, so the result depends on the ram speed and the number of pole
    # pairs
    "the switching inverter": [
        *[(r, k, "<=", v) for r in SWITCHING for k, v in (("instantaneous_outside", SHORT), ("instantaneous_deviation", LINK), ("stroke_deviation", PEAK))],
        *[(r, "time_too_slow", "<=", SHORT) for r in SWITCHING if "4_pole" not in r],
        # With the small filter, the voltage with its ripple is outside the limit with each
        # motor. The average isn't
        *[(r, "instantaneous_outside", ">", SHORT) for r in SMALL], *[(r, "longest_outside", "<=", SHORT) for r in SMALL],
        # With a dead time of 1 µs, 60 µF with 60 µF or 120 µF, and two capacitors of 80 µF,
        # aren't sufficient
        *[(f"switching_all_{c}uF", "instantaneous_outside", ">", SHORT) for c in ("50_80", "60_120", "80_80")],
        *[(f"switching_all_{c}uF{d}", "instantaneous_deviation", "<=", LINK) for c in ("60_180", "80_160", "80_240", "100_100", "100_300") for d in BOTH], ("margin_100_100uF_all_ideal", "largest_oscillation", ">", 1),
        # The slow controller makes the link oscillate with this inverter too. A dead time
        # of 1 µs damps the oscillation
        ("switching_slow_no_dead_time", "longest_outside", ">", SHORT), ("switching_slow_no_dead_time", "oscillation", ">", LINK),
        ("switching_slow_no_dead_time", "oscillation_frequency", ">=", 990), ("switching_slow_no_dead_time", "oscillation_frequency", "<=", 1010),
        ("switching_slow", "longest_outside", "<=", SHORT), ("switching_slow", "oscillation", ">", 1),
    ],
    "the known limits": [("sag_3_pole_pairs", "time_too_slow", ">", SHORT), ("sag_4_pole_pairs", "time_too_slow", ">", SHORT),
                         # Four pole pairs, more air load and the delay together: the link
                         # is stable, and the ram is a little too slow
                         ("margin_fast_all", "time_too_slow_2L", ">", SHORT),
                         # With four pole pairs, the dead time takes the voltage that the
                         # motor needs at 200 V. Without it, the ram is a little too slow
                         ("recommended_switching_all_4_pole_pairs", "time_too_slow", ">", SHORT),
                         ("recommended_switching_all_4_pole_pairs_no_dead_time", "time_too_slow", ">", SHORT),
                         # A motor inductance 10 % low with all tolerances: the link is
                         # stable, and the ram is too slow
                         ("low_motor_L_all", "longest_outside", "<=", SHORT), ("low_motor_L_all", "late_deviation", "<=", LINK), ("low_motor_L_all", "time_too_slow", ">", SHORT),
                         # With controllers that assume the nominal flux, a cold motor is
                         # too slow
                         ("cold_high_flux_nominal_setting", "lowest_rate", "<", RATE)],
    "the published data and the energy balance": [
        *[(r, k, op, v + d) for r, q in PUBLISHED.items() for k, (v, t) in q.items() for op, d in ((">=", -t), ("<=", t))],
        ("rig", "frequency_error", "<=", 12), ("rig", "growth", ">", 0), ("rig_1000uF", "growth", "<", 0),
        ("generated_c", "largest_difference_from_blocks", "<=", 0.01), ("generated_c", "largest_link_difference_from_blocks", "<=", 0.1), *[(r, "energy_error", "<=", 0.01) for r in STROKES],
        # The rectifier of the supply has to stay below its limit
        *[(r, "rectifier_use", "<", 100) for r in STROKES if "ideal" not in r],
    ],
}
OPS = {"<=": lambda a, b: a <= b, ">=": lambda a, b: a >= b, "<": lambda a, b: a < b, ">": lambda a, b: a > b}


def read(name):
    return json.loads((RUNS / f"{name}.metrics.json").read_text())


def write_csv(name, header, rows):
    with (RUNS / f"{name}.csv").open("w", newline="") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(header)
        w.writerows(rows)


def oscillation(times, values):
    """Return the time and half the height of each swing, the frequency and the growth rate."""
    swings = [((a + b) / 2, abs(y - x) / 2) for a, b, x, y in zip(times, times[1:], values, values[1:])]
    frequency = (len(times) - 1) / 2 / (times[-1] - times[0])
    t, z = [s[0] for s in swings], [math.log(s[1]) for s in swings]
    mt, mz = sum(t) / len(t), sum(z) / len(z)
    return swings, frequency, sum((a - mt) * (b - mz) for a, b in zip(t, z)) / sum((a - mt) ** 2 for a in t)


def number(value, unit):
    return {"value": round(value, 6), "unit": unit}


HASHES = json.loads(sys.argv[1]) if len(sys.argv) > 1 else {}
if not HASHES or not all(re.fullmatch("[0-9a-f]{64}", h) for h in HASHES.values()):
    sys.exit('The first argument must be the model hashes, such as {"SpoilerActuator": "..."}')
runs = [read(name) for name in STROKES + OTHERS]

# The size of the damping branch: one curve per resistance, and all metrics in one run
size = {"id": "branch_size", "component": "FlightControlActuatorDemo.Examples.SpoilerActuatorSag",
        "inputs": {"C_branch_uF": ", ".join(map(str, SIZES)), "R_branch": ", ".join(map(str, RESISTANCES))}, "metrics": {}}
table = {(k, c, r): read(f"branch_{k}_{c}")["metrics"][f"deviation_{r}_ohm"]["value"] for k in KINDS for c in SIZES for r in RESISTANCES}
rows = []
for c in SIZES:
    for k in KINDS:
        for r in RESISTANCES:
            size["metrics"][f"{k}_{c}uF_{r}ohm"] = number(table[k, c, r], "V")
    fast, slow = (max(table[k, c, 2.0] for k in ("accel", "accel2L", other)) for other in ("sag2L", "slow2L"))
    size["metrics"][f"worst_{c}uF"] = number(fast, "V")
    rows.append([c, *[round(table[k, c, 2.0], 4) for k in KINDS], round(fast, 4), round(slow, 4)])
write_csv("branch_size", ["C_branch_uF", *[f"{k}_V" for k in KINDS], "fast_V", "slow_V"], rows)
for name, column in (("smallest_branch", -2), ("smallest_branch_slow", -1)):
    # Smallest size from which every larger size stays within the limit in the acceleration
    # and late in the sag. This is stricter than the requirement, which permits short
    # transients
    passes = [r[0] for r in rows if all(q[column] <= LINK for q in rows if q[0] >= r[0])]
    size["metrics"][name] = number(min(passes), "µF")
runs.append(size)

# With the slow controller, the link oscillates only in a band of inductances: the first and
# the last value of this band
margin = next(r for r in runs if r["id"] == "margin_slow")["metrics"]
with (RUNS / "margin_slow.csv").open() as f:
    scan = list(csv.DictReader(f))
above = [(float(r["inductance_ratio"]), float(r["oscillation_V"]) >= 1 or float(r["longest_outside_ms"]) > SHORT) for r in scan]
band = [x for x, _ in itertools.takewhile(lambda p: p[1], itertools.dropwhile(lambda p: not p[1], above))]
# In this band, the link oscillates at half the sample rate, for each inductance
tones = [float(r["frequency_Hz"]) for r in scan if float(r["inductance_ratio"]) in band]
margin["band_lowest_frequency"], margin["band_highest_frequency"] = number(min(tones), "Hz"), number(max(tones), "Hz")
cause = next(r for r in runs if r["id"] == "cause_slow")["metrics"]
cause["limit_to_oscillation"] = number(cause["oscillation_start"]["value"] - cause["limit_reached"]["value"], "ms")
margin["band_start"], margin["band_end"] = number(band[0], "times"), number(band[-1], "times")

# The recommended design over all sag times, bus voltages and tolerances
sags = [read(r)["metrics"] for r in SAGS if r != "generated_c"]
KEYS = ["stroke_deviation", "longest_outside", "lowest_rate", "peak_current"]
write_csv("sag_times", ["run", "deviation_V", "longest_outside_ms", "lowest_rate_mm_s", "peak_current_A"],
          [[r, *(round(read(r)["metrics"][k]["value"], 4) for k in KEYS)] for r in SAGS if r != "generated_c"])
runs.append({"id": "sag_times", "component": "FlightControlActuatorDemo.Examples.SpoilerActuatorSag", "inputs": {"runs": ", ".join(r for r in SAGS if r != "generated_c")},
             "metrics": {"largest_deviation": number(max(m["stroke_deviation"]["value"] for m in sags), "V"),
                         "longest_outside": number(max(m["longest_outside"]["value"] for m in sags), "ms"),
                         "longest_too_slow": number(max(m["time_too_slow"]["value"] for m in sags), "ms"),
                         "lowest_rate": number(min(m["lowest_rate"]["value"] for m in sags), "mm/s")}})

# The laboratory test: the size of each swing, measured and calculated
with (ROOT / "data" / "measured_link_oscillation.csv").open() as f:
    points = [(float(r["time_s"]), float(r["link_change_V"])) for r in csv.DictReader(f)]
swings, frequency, growth = oscillation(*zip(*points))
write_csv("rig_measured", ["time_s", "swing_V"], [[round(a, 5), round(b, 4)] for a, b in swings])
measured = {"id": "rig_measured", "kind": "reference", "csv": "rig_measured.csv", "inputs": {"C_filter": 500e-6},
            "source": "Awan, 2011, figure 2.12, read from the published trace",
            "metrics": {"frequency": number(frequency, "Hz"), "growth": number(growth, "1/s"),
                        "first_swing": number(swings[0][1], "V"), "last_swing": number(swings[-1][1], "V")}}
with (RUNS / "rig.csv").open() as f:
    curve = [(float(r["time_s"]), float(r["link_change_V"])) for r in csv.DictReader(f)]
curve = [p for p in curve if p[0] > 0.0005]
turns = [curve[i] for i in range(1, len(curve) - 1) if (curve[i][1] - curve[i - 1][1]) * (curve[i + 1][1] - curve[i][1]) < 0]
write_csv("rig_swings", ["time_s", "swing_V"], [[round(a, 5), round(b, 4)] for a, b in oscillation(*zip(*turns))[0]])
rig = next(r for r in runs if r["id"] == "rig")
rig["metrics"]["frequency_error"] = number(100 * abs(rig["metrics"]["frequency"]["value"] / frequency - 1), "%")
runs.append({**rig, "id": "rig_swings", "metrics": {}})

old = json.loads((RUNS / "run_record.json").read_text()) if (RUNS / "run_record.json").exists() else {}
models, extra = [], []
for r in runs:
    component = r.pop("component")
    r["model"] = component.split(".")[-1]
    r["model_hash"] = HASHES[r["model"]]
    r["csv"] = f"{r['id']}.csv"
    if component not in [m["component"] for m in models]:
        models.append({"id": r["model"], "component": component, "library": ".", "screenshots": []})
    for part in ("stroke", "entry"):
        if (RUNS / f"{r['id']}_{part}.csv").exists():
            extra.append({**r, "id": f"{r['id']}_{part}", "csv": f"{r['id']}_{part}.csv", "metrics": {}})
metrics = {r["id"]: r["metrics"] for r in runs}
runs += [*extra, measured]
kernel = re.search(r'kernel = "(.*?)"', (ROOT / "Project.toml").read_text()).group(1)
tests = old.get("tests", {})
if "--tests-passed" in sys.argv:
    tests = {"passed": True, "groups": ["Generated", "Link", "Sag", "Corners", "Data", "Switching", "Parts", "Code"], "log": "runs/tests.log", "model_hashes": HASHES}
elif tests.get("model_hashes") != HASHES:
    tests = {"passed": False, "note": "the model changed after the last test run"}
acceptance = []
for about, checks in CHECKS.items():
    done = []
    for run, metric, op, limit in checks:
        value = metrics[run][metric]["value"]
        done.append({"about": about, "run": run, "metric": metric, "op": op, "limit": limit, "value": value, "met": OPS[op](value, limit)})
        if not done[-1]["met"]:
            print("NOT MET", run, metric, value, op, limit)
    print(f"{sum(a['met'] for a in done)} of {len(done)}: {about}")
    acceptance += done
# The registered version of the motor library that Manifest.toml resolved to
library = re.search(r'\[\[deps\.ElectricDriveDemoComponents\]\](.*?)(?=\n\[\[|\Z)', (ROOT / "Manifest.toml").read_text(), re.S).group(1)
library = {k: re.search(rf'^{k} = "(.*?)"', library, re.M).group(1) for k in ("version", "git-tree-sha1")}
record = {"dyad_version": kernel, "library": {"name": "ElectricDriveDemoComponents", **library}, "platform": platform.system(), "date": datetime.date.today().isoformat(),
          "tests": tests, "acceptance": acceptance, "runs": runs, "models": models}
for m in models:
    before = next((o for o in old.get("models", []) if o["id"] == m["id"]), {})
    m.update({k: before.get(k, []) for k in ("screenshots", "live")})
if "captures" in old:
    record["captures"] = old["captures"]
(RUNS / "run_record.json").write_text(json.dumps(record, indent=1, ensure_ascii=False) + "\n")
