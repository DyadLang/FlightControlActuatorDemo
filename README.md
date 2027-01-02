# FlightControlActuatorDemo

<!-- story:start sources=72f67d52807d body=ac18a1f663f3 - generated from deck/deck.json; edit that and build the deck again -->
**Supply Stability Analysis of an Electric Spoiler Actuator.** System simulation of the generator, input filter, motor drive, ball screw and spoiler.

## Problem

A spoiler is a panel on the top of an aircraft wing. An electric motor turns a screw, and the screw moves a ram that opens and closes the panel. The spoiler helps to control roll and to decrease lift.

The motor drive takes constant power. When its input voltage (the link voltage) decreases, its current increases. This cancels the damping of the filter between the supply (the bus) and the drive.

**Requirement:** The link voltage must stay within 6 V of the bus, also with twice the inductance. In a sag to 200 V, the ram must keep 95 % of its rated speed. Transients below 10 ms and 60 V are permitted.

## Model

The supply, input filter, sampled controller, motor drive, ball screw and spoiler. A three-phase motor replaces the DC equivalent of the published simulation.

![Complete spoiler actuator](media/diagrams/SpoilerActuatorSag.png)

## Result

**The filter check of an electric spoiler actuator must include its controller and inverter.**

![Link voltage against time](media/readme-result.svg)

| Result | Value |
|---|---|
| Filter sized for the ripple, 3 % more assumed flux: largest difference late in the sag. Limit: 6 V | 13.1 V |
| Recommended design under the same conditions: the same difference | 4.5 V |
| Recommended design under the same conditions: lowest ram speed. Limit: 54.8 mm/s | 55.3 mm/s |

Use a filter capacitor of 100 µF, a damping branch of 200 µF with 2 Ω, and a sample period of 0.25 ms. Late in the sag, the link voltage then stays within 6 V of the bus, also with twice the inductance. The ram keeps 95 % of its rated speed. A deeper sag or another motor can make the ram too slow. A bench test must confirm this prediction.

**Limits:** The simulated amplitude is 40 % to 80 % too large. The frequency is 35.3 Hz, against 32.4 Hz measured. Two other tests do not agree. No test has field weakening. The oscillation in the sag is a prediction.

**Technical notes:** [`docs/notes.md`](docs/notes.md) discusses the model, the decisions behind it and what we learned.

*Draft: the model does not explain the measurement yet.*
<!-- story:end -->

## Run it

You need Dyad 3.6.0 and a C compiler for the generated controller code. `Pkg.instantiate()` installs
the libraries from the JuliaHub package server.

```julia
using FlightControlActuatorDemo.Examples
# The usual check with a constant-power load, at 200 V
PublishedFilterCheckTransient(V_drop = 70, L_filter = 600e-6)
DampedFilterCheckTransient(V_drop = 70, L_filter = 600e-6)
# The complete actuator at 270 V, with the published and the damped filter
SpoilerActuatorTransient(L_filter = 600e-6)
SpoilerActuatorDampedFilterTransient(L_filter = 600e-6)
# The sag to 200 V with the damped filter, with a controller at 0.5 ms and at 0.05 ms
SpoilerActuatorSagTransient(L_filter = 600e-6, Ts_outer = 5e-4)
SpoilerActuatorSagTransient(L_filter = 600e-6)
# The recommended design: 100 µF, a branch of 200 µF and a sample every 0.25 ms
SpoilerActuatorRecommendedTransient(L_filter = 600e-6)
# A filter sized for the ripple: 50 µF and a branch of 80 µF, 20 % low. It passes the check, also on an ideal bus, and
# oscillates in the actuator
DampedFilterCheckTransient(V_drop = 70, L_filter = 600e-6, C_filter = 40e-6, C_branch = 64e-6)
DampedFilterCheckIdealBusTransient(V_drop = 70, L_filter = 600e-6, C_filter = 40e-6, C_branch = 64e-6)
SpoilerActuatorRecommendedTransient(L_filter = 600e-6, C_filter = 40e-6, C_branch = 64e-6, air_load = 1.1, next_tick = true)
# Three other corrections: a higher current limit, a larger capacitor, and a filter on the measured voltage
SpoilerActuatorSagTransient(L_filter = 600e-6, Ts_outer = 5e-4, i_limit = 24.5)
SpoilerActuatorSagTransient(L_filter = 600e-6, Ts_outer = 5e-4, C_branch = 150e-6)
SpoilerActuatorSagTransient(L_filter = 600e-6, Ts_outer = 5e-4, w_weakening = 4000)
# All tolerances together: load, pole pairs, capacitors 20 % low and a delay of one sample
SpoilerActuatorRecommendedTransient(L_filter = 600e-6, air_load = 1.1, p = 4, flux_assumed = 1.0, C_filter = 80e-6, C_branch = 160e-6, next_tick = true)
# The controller as generated C, and an inverter that switches
SpoilerActuatorGeneratedCTransient()
SpoilerActuatorSagSwitchingTransient()
# The same inverter for the whole stroke, with the damped filter and a controller at 0.05 ms
SpoilerActuatorSagSwitchingTransient(stop = 0.72, L_filter = 600e-6, C_filter = 25e-6, C_branch = 75e-6, Ts_outer = 5e-5)
# The published simulations and the published laboratory test
PublishedActuatorTransient()
PublishedActuatorGeneratorBusTransient()
DriveTestRigTransient()
```

The first run in a session compiles the model and takes a few minutes. The switching inverter takes about two minutes, and about a quarter of an hour for the whole stroke.

## Files

- [`docs/notes.md`](docs/notes.md): technical discussion and next steps
- [`docs/adapt.md`](docs/adapt.md): how to change the model for another actuator
- [`docs/reference.md`](docs/reference.md): detailed results, model parts and tests
- [`data/SOURCES.md`](data/SOURCES.md): published data, conversions and their limits
- `deck/deck.html`: interactive slides. Download the file and open it in a browser
- [`deck/deck.pdf`](deck/deck.pdf): PDF copy of the slides
- [`runs/run_record.json`](runs/run_record.json): saved runs behind each number
