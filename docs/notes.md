# Technical notes: supply stability of an electric spoiler actuator

## The first oscillation

A drive with a fast current loop holds its power. If the link voltage V falls, the current rises. The drive behaves like a negative resistance of −V²/P and cancels the damping of the input filter. The filter becomes unstable above

```
P_max = R · C · V² / L
```

where R is the series resistance, C the capacitance and L the inductance of the filter. This is 1.3 kW for the published filter at 270 V. The drive takes up to 4518 W.

With twice the inductance, the published filter lets the link move 105 V from the bus. A branch of 75 µF and 2 Ω decreases this to 5.7 V. The limits of 6 V, 10 ms and 60 V come from MIL-STD-704F. Here, they apply inside the equipment, and the 6 V include the voltage drop of the filter.

## The second oscillation

The usual check replaces the drive with a constant-power load. At 200 V, the damped filter passes it with up to 4 times the published inductance, and with up to 2.5 times on an ideal bus, which adds no damping (`margin_check*`).

After a fault, the standard permits a low bus voltage for up to 7 s. We use 200 V. The complete actuator then needs field weakening. It adds a negative d-axis current, and without it the ram slows to 43.5 mm/s. Late in the sag, the air load is highest and the motor reaches its current limit of 22.29 A. From there, a lower link voltage leaves less current for the torque, so the power **follows the voltage**. The hold of 0.5 ms and the current loop delay the power by about 0.4 ms, more than a third of a period. The filter then loses its damping.

In `cause_slow`, with twice the inductance, the oscillation starts 17 ms after the motor reaches its limit. With a limit of 24.5 A, the motor needs only 22.9 A, and the link is stable. This case is close to the limit: with 3 % less air load, 0.4 V remain.

Without a computing delay, the link oscillates from 1.6 to 3.25 times the published inductance, at **half the sample rate**.

## Which correction?

The table shows which limit the design misses for more than 10 ms (an oscillation counts as one transient), with up to twice the inductance and an averaged inverter: the link (6 V) or the ram speed (54.8 mm/s). "All" combines the three columns before it.

| Design | Nominal | Four pole pairs, capacitors 20 % low | 10 % more air load | Delay of one sample | All |
|---|---|---|---|---|---|
| 0.5 ms, no change | link | link | link | meets it | link, speed for 60 ms |
| 0.5 ms, limit 24.5 A | meets it | meets it | meets it | meets it | link |
| 0.5 ms, branch of 150 µF | meets it | meets it | meets it | meets it | speed for 21 ms |
| 0.25 ms | meets it | meets it | meets it | meets it | link, speed for 63 ms |
| 0.05 ms | meets it | meets it | meets it | meets it | speed for 15 ms |
| **0.25 ms, 100 µF and 200 µF** | meets it | meets it | meets it | meets it | speed for 16 ms |

Up to four times the inductance, only the last two designs have no oscillation above 1 V in any column. **The switching inverter decides between the last two.**

## Inverter that switches

With a controller at 0.05 ms, the small filter is stable. But its voltage drop of 3 V and its ripple together are 7.9 V, and 7.3 V with nominal parts.

**A filter sized for the ripple oscillates too.** A filter capacitor of 50 µF and a branch of 80 µF, both 20 % low, pass the usual check with twice the inductance, also on an ideal bus. Their drop and ripple are 5.6 V. But with a sample every 0.25 ms, a delay of one sample and 10 % more air load, the link oscillates by 7.4 V at 850 Hz, and by 8.8 V on an ideal bus (`ripple_sized_*`). With a higher current limit, without the delay or at 0.05 ms, the link is stable with both supplies. With the switching inverter, it moves 13.1 V from the bus, and 8.4 V with a dead time of 1 µs, which adds damping.

**A rule of 6 dB** between the impedances of filter and load rejects this filter with twice the inductance (1.7 dB). It accepts the filter with the published inductance (6.6 dB), but on an ideal bus the link then oscillates by 8.6 V.

**The flux setting decides if the motor reaches its limit.** The controllers assume 3 % more flux than nominal. This keeps voltage in reserve, and it takes current. With the nominal value, the same filter is stable (5.7 V with the switching inverter), except on an ideal bus with a motor at 120 °C and 2 % less flux (8.8 V). But without the reserve, a motor at −40 °C with 2 % more flux is too slow for 23 ms with all tolerances, against 4 ms (`*flux*`).

**A filter capacitor of 100 µF and a branch of 200 µF with 2 Ω keep the link within 6 V in each case**, also at other speeds and temperatures. With twice the inductance, capacitors 20 % low, 10 % more air load and a delay of one sample, the largest deviation late in the sag is 4.2 V to 4.8 V with four, five or six pole pairs, without dead time and with 1 µs. The small filter gives 7.5 V to 9.3 V. With 1 µs, 80 µF and 160 µF give 5.3 V. Two capacitors of 60 µF at 0.05 ms have no margin: up to 6.0 V.

With 0.5 ms, the ram is not always fast enough. The cost is 300 µF instead of 100 µF.

## Limits of the design

- **Ram speed.** With all tolerances, the ram needs the nominal motor inductance and five or six pole pairs. With 10 % less inductance, it reaches 54.0 mm/s and is too slow for 39 ms. With four pole pairs, this is 14 ms, and 112 ms if the dead time is not compensated. With 2 % more flux at −40 °C, it is too slow for 92 ms if the dead time is not compensated. With 2 % less flux at 120 °C on an ideal bus, this is 15 ms.
- **Depth of the sag.** 200 V is our choice. At 202.5 V, `cause_slow` is stable, and the filter sized for the ripple is stable at 205 V with the generator, and at 207.5 V on an ideal bus. At 195 V, the recommended ram is too slow for 38 ms with all tolerances. Its link is stable down to 190 V.
- **Not in the model:** core loss and magnetic saturation. Each one increases the current, and saturation decreases the inductance.

## Comparison with published data

On an ideal bus, the published simulation shows an oscillation between about 145 V and 385 V. The model gives 138 V to 386 V, with no fit. The generator and the rectifier add damping: 214 V to 350 V published, 223 V to 341 V here. For a laboratory test of another drive behind an LC filter, the model gives 35.3 Hz against 32.4 Hz measured. Two other tests do not agree. We found no measured data for the second oscillation.

## Next steps

1. **Measure the link voltage in a sag to 200 V** under the conditions of the filter sized for the ripple: five pole pairs, 40 µF and 64 µF, twice the inductance, 10 % more load, 0.25 ms with a delay of one sample, and a flux setting 3 % above nominal. Compensate the dead time. First check that the motor stays at its current limit. The link must then oscillate near 850 Hz. This must stop with a higher limit, with the nominal flux setting or with the recommended capacitors.
2. **Calculate the ripple current and the mass of the capacitors.**
