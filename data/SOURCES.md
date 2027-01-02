# Data sources

What the model takes from published work, how the values were converted, and which results the
data supports.

## A. Published actuator and filter

K. P. Louganski, *Modeling and Analysis of a DC Power Distribution System in 21st Century
Airlifters*, master's thesis, Virginia Tech, 30 September 1999.
[Document](https://vtechworks.lib.vt.edu/bitstreams/61d98ef2-e529-4952-9314-a60c7507d0d4/download),
read 30 December 2026. The thesis names Lockheed Martin Control Systems as the source of the
actuator parameters. It has no license statement for reuse, so this repository cites values and
doesn't copy figures or files.

The actuator moves an inboard spoiler from a 270 V bus. Tables A.5 to A.7 and section 4.4.2 give:

| Quantity | Published | In the model |
|---|---|---|
| Filter | 300 µH with 0.1 Ω, 25 µF with 0.01 Ω, 0.12 Ω in series | the same |
| Increased damping resistance | 0.65 Ω in series | `R_damping = 0.65` |
| Motor resistance and inductance (DC equivalent) | 0.5 Ω, 0.45 mH | 0.25 Ω and 0.225 mH per phase |
| Back-EMF constant (DC equivalent) | 0.129 V·s/rad | flux 14.9 mWb with 5 pole pairs |
| Current limit | 19.3 A | 22.29 A peak phase current, 19.3 × 2/√3 |
| Rotor inertia, drag | 2.43×10⁻⁴ in·lb·s², 3.125×10⁻⁴ in·lb·s | 2.746×10⁻⁵ kg·m², 3.531×10⁻⁵ N·m·s |
| Motor turn per ram travel | 249.6π rad/in | 30 872 rad/m |
| Actuator stiffness | 9.0×10⁵ lbf/in | 1.576×10⁸ N/m |
| Ram mass, drag | 5.43×10⁻³ lbf·s²/in, 15 lbf·s/in | 0.951 kg, 2627 N·s/m |
| Panel inertia, damping | 36.2 in·lb·s², 1702 in·lb·s | 4.09 kg·m², 192.3 N·m·s |
| Horn radius | 4.9 in | 0.12446 m |
| Horn and structure stiffness | 1.0×10⁶ and 5.0×10⁵ | 5.838×10⁷ N/m, the two in series |
| Speed limit | 6.8 V over 3.82 mV·s/rad | 1780 rad/s, or 57.66 mm/s |
| Position gain | 76 × 1.6 V/in, over 3.82 mV·s/rad | 40.6 1/s |
| Stroke | 1.5 in, 18° | 38.1 mm |
| Switching frequency (page 82) | 20 kHz | 20 kHz in the variant that switches |

What to know about the filter:

- **It comes from the stability study in section 4.4.2.** Table A.4 lists another input filter for
  the same actuator, 10 µH and 1 mF. By the formula `R C V²/L`, its limit is hundreds of kilowatts, so
  we don't expect it to oscillate. The small filter shows the problem. It isn't the only published
  choice.
- **The source reports that 0.65 Ω is enough with the real bus, and not with an ideal bus** (page 92). In this
  model, 0.65 Ω still fails the requirement in the acceleration, because of the voltage drop
  (`series_resistor`), and the link oscillates in the sag (`no_branch_resistor`). The source has no sag and no
  limit of 6 V.

The supply comes from tables A.2 and A.3 and section 4.3:

| Quantity | Published | In the model |
|---|---|---|
| Generator | 200 V line to line, 60 Hz, 0.01 Ω | the same, in d/q coordinates |
| Boost rectifier | 18 µH, 350 µF with 0.01 Ω | the same, averaged |
| Regulator | three gains of the voltage and current loops | the same |
| Cable | 1.13 mΩ/ft, 1 nH/ft, 10 ft | 11.3 mΩ. We left out the inductance, see below |

Decisions that the source doesn't settle:

- **Pole pairs.** The source describes the motor by a DC equivalent and gives no pole number. Five
  pairs are assumed. The number has two effects. It sets the current that field weakening needs in the sag, and so the
  distance to the current limit. Near this limit, the link can oscillate. It also sets the electrical frequency of
  the motor. With five pairs, 15 times this frequency is close to the switching frequency. With a dead time, the link
  current then has a slow component near 1 kHz. The recommended capacitors pass with four, five and six pairs.
- **Dead time.** The source gives none. We examined no dead time, which is close to a drive that compensates it, and 1 µs
  without compensation. The averaged inverter has none.
- **Stiffness units.** The table prints in·lb/rad for the horn and the structure. Read as lbf/in,
  they reproduce the published deflection of 0.4° with the spoiler closed. Read as printed, they
  don't. The model uses lbf/in.
- **Air load.** The force comes from the motor current in the plot of the opening and closing strokes
  (figure 5.3): 10.6 A when closed, about 4.15 A at 10° and 1.6 A at 18°. The reading error is about
  0.2 A. The published gear efficiency of 0.85 isn't a separate part of the model. The force includes
  the gear loss instead: 43.3, 16.5 and 6.25 kN. The load pushes the spoiler open. In the same figure,
  the motor returns power while the spoiler opens, and its power rises while the spoiler closes.
- **Controllers.** The sampled current loop, the speed loop and field weakening are ours. The published
  controller is in `PublishedActuator`.

- **The sag.** The source has no sag. The sag to 200 V is a test condition that the supply model imposes, like a
  programmable supply on a test bench: the generator voltage and the reference of the regulator fall together. With
  the published reference, the regulator holds the bus above 264 V also when the generator falls by 26 %.
- **Sample period of 0.5 ms.** This value is our assumption. NXP application note
  [AN12214](https://www.nxp.com/docs/en/application-note/AN12214.pdf) (revision 1, 2022, section 3.1.2.8) says that the
  slow loop, which has the speed control, is "usually ten times slower than the fast loop". With one sample for each
  period of a 20 kHz inverter, this rule gives 0.5 ms. Our current loop samples twice in each period, and the rule then
  gives 0.25 ms. The recommended design uses 0.25 ms. With the small
  filter, 0.25 ms fails when all tolerances occur together. That field weakening
  is in the slow loop, and that it reads the link voltage without a filter, are also our assumptions. The drive of the
  laboratory test below filters this voltage at 600 rad/s.
- **Damping.** The source gives no damping for the screw and the horn. Both have 1 % of critical.
- **Filter inductance.** The source gives 300 µH, and the link is stable with this value. The failing case needs 1.6
  times as much. The failing case needs about
  180 µH more. The published inductance of the cable, 1 nH per foot, is very low: two wires close together have about
  0.1 µH to 0.2 µH per foot. But 100 feet of such a cable add only about 20 µH, and the 10 feet in the model less than 1 % of
  the filter. The supply has a capacitor of 350 µF in front of the filter, so it cannot add this much either. Another inductor or a second filter in series can. We examined a quarter to seven times the
  published value. Twice the value is the margin that our requirement asks for.
- **Temperature.** The source gives none. The resistance of copper and the flux of samarium-cobalt magnets
  change with typical coefficients, from −40 °C to 120 °C.

**Comparison.** `PublishedActuator` and `PublishedActuatorGeneratorBus` repeat the published simulations, with the
published motor equivalent and controller. No parameter was adjusted to fit. The readings have an error of a few volts.

| Quantity, while the motor accelerates | Published | Model |
|---|---|---|
| Ideal bus (figure 4.31): link voltage | 145 V to 385 V | 138 V to 386 V |
| Real bus (figure 4.36): link voltage | 214 V to 350 V | 223 V to 341 V |
| Real bus: bus voltage | 266 V to 282 V | 267 V to 282 V |
| Real bus: highest current from the bus | 30 A | 26.6 A |
| Real bus with 0.65 Ω (figure 4.41): link voltage | 255 V to 300 V | 256 V to 302 V |

The current has the largest difference, 11 %. The oscillation of the link voltage is also about 13 % smaller in the
model, 119 V from lowest to highest against 136 V. We did not examine why. This is agreement between two simulations,
not a measurement.

## B. Measured oscillation of a drive behind an LC filter

A.-B. Awan, doctoral thesis, Institut National Polytechnique de Lorraine, Nancy, 2011,
[HAL tel-01749453](https://hal.univ-lorraine.fr/tel-01749453v1/document), read 30 December 2026. We found no
license for the figures. `measured_link_oscillation.csv` holds our own readings of 52 peaks from
the oscilloscope trace in figure 2.12 (no stabilization), with a reading error of about 0.1 V and
2 ms.

The rig is a 200 V supply, a filter of 39.5 mH, 1.1 Ω and 500 µF, and a permanent-magnet motor at
constant speed. Its current steps from 5.66 A to 6.56 A (power-invariant scaling, which is 4.62 A to
5.36 A peak). The drive samples at 100 µs and filters the measured link voltage at 600 rad/s.

**Comparison.** `DriveTestRig` uses the same `MotorDrive` as the spoiler actuator, with the data
of the rig. No parameter was adjusted to fit.

| Quantity | Measured | Model |
|---|---|---|
| Frequency | 32.4 Hz | 35.3 Hz |
| Growth rate | 1.06 1/s | 1.26 1/s |
| First swing | 2.5 V | 3.5 V |
| Supply current before and after the step | 2.23 A, 2.75 A | 2.31 A, 2.71 A |
| 1000 µF instead of 500 µF | stable in the published analysis | stable |

**What doesn't agree.** The thesis also shows two tests with an added stabilizing control. The
measured oscillation then decays at about 10 1/s and 46 1/s. The model gives about 2 1/s and
23 1/s with our version of that control. We didn't find the cause. This control isn't part of the model or of
any conclusion.

The rig oscillates at 32 Hz and about 0.5 kW. The actuator oscillates at 1.8 kHz and up to 4.6 kW in the
acceleration, and at 1 kHz in the sag.
The rig also filters the measured link voltage at 600 rad/s. The drive of the actuator model doesn't,
because its source describes no such filter.
The rig has no field weakening. The measurement therefore supports the mechanism of the
first oscillation. It doesn't validate the drive at 1.8 kHz, the voltages of the spoiler actuator or the second
oscillation in the sag, and we found no measured data for them.

The growth rate is weak evidence. It is a small difference between the damping and the effect of the
constant power, so a few percent in the filter resistance can change it by half.

## C. Supply limits

MIL-STD-704F, *Aircraft Electric Power Characteristics*, 12 March 2004, 270 V DC: 250 V to 280 V in
steady state, and a ripple amplitude of at most 6 V. The standard sets these limits at the
terminals of the equipment. Applying the 6 V to the link inside the equipment is our requirement.

The 6 V is a limit for steady state. Transients have their own limits, and a normal transient may
reach 200 V for 10 ms. We apply the 6 V while the motor accelerates and after the sag has settled.
A transient of the link may last 10 ms and reach 60 V from the bus at most. The envelope of a normal
transient (figure 16) holds 200 V for 10 ms, and it reaches 330 V, which is 60 V above nominal. The lasting
sag to 200 V is abnormal operation: a fault in the electrical system that the protective devices have not yet removed.
Figure 17 permits any lower voltage for up to 7 s, and at least 240 V after that. In this case, section 4.2.2.2
permits the equipment to lose performance, unless its own specification says otherwise. Our requirement asks
the spoiler to close in this time. The depth of 200 V is our choice. The requirement counts an oscillation that passes the
limit again and again as one transient, which ends after 5 ms within the limit.

The second requirement is also ours: in the sag, the ram keeps 95 % of the published speed
limit, which is 54.78 mm/s, until the position loop slows it down. An earlier version rounded this up to
55 mm/s without a reason. A transient below 10 ms is permitted here too. The recommended design has dips of
2.1 ms at most, down to 54.1 mm/s, when the bus falls and the motor is cold. An earlier version
did not permit these dips, and this was a reason for a sample every 0.05 ms. But they do not change the time in which
the spoiler closes. With more air load and several tolerances together, the ram is too slow for longer (`docs/notes.md`).
