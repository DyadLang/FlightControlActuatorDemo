# Adapt the model

Each row is one change for another actuator. Change one row, run the analysis, and compare with the requirement.

| To change | Where | What it affects |
|---|---|---|
| Actuator size and load | Parameters of `screw`, `spoiler` and `drive` in `dyad/Examples/SpoilerActuator.dyad` | Power of the drive, and with it the damping that the filter needs |
| Input filter | The replaceable part `filter` of `SpoilerActuator`. `InputFilter` and `DampedInputFilter` extend `PartialInputFilter`, which has the four pins | Stability of the link, size of the capacitor |
| Supply | The replaceable part `bus`. `GeneratorSupply` has a generator and a rectifier, `AircraftSupply` is ideal | Impedance of the bus, depth and speed of a sag |
| Inverter | The replaceable part `drive`. `MotorDrive` is averaged, `SwitchingMotorDrive` switches. Its sample period `Ts` also sets the switching frequency, `1 / (2 * Ts)` | Ripple, dead time and slow movement of the link voltage, size of the capacitors, simulation time |
| Controller | `Ts_outer`, `w_weakening` and `flux_assumed` of `SpoilerActuator`. For another control law, the replaceable part `controller` | Reaction to an oscillation of the filter, speed in a sag |
| Requirement | The limits in `scripts/run_record.py` and `test/helpers.jl` | Which design passes |

## Example: a smaller filter for a smaller load

1. Open `dyad/Examples/DampedFilterCheck.dyad` and its analysis `DampedFilterCheckTransient`.
2. Run the analysis with your power and your filter: `DampedFilterCheckTransient(P = 2000, L_filter = 200e-6, C_branch = 40e-6)`.
3. Plot `filter.v_link`. If an oscillation remains after the load step at 30 ms, increase `C_branch`.
4. Run the complete actuator with the same filter: `SpoilerActuatorSagTransient(L_filter = 200e-6, C_branch = 40e-6)`.
5. Plot `link_deviation`. This run includes the sampled controller, so it can fail when the check passes.

## Add your own filter

1. Create a component in `dyad/Components/` that extends `PartialInputFilter`. To add parts to the published filter, extend `InputFilter` instead, as `DampedInputFilter` does.
2. Connect your parts between the pins `bus_p` and `bus_n` and the pins `link_p` and `link_n`.
3. Create an actuator with it: `extends SpoilerActuator(filter = MyFilter(...))`.
4. Compile the library and run the two analyses again.

## Before you show new results

- Run the test groups `Link`, `Sag`, `Corners` and `Switching`.
- Run the switching inverter at several ram speeds, such as `SpoilerActuatorSagSwitchingTransient(stop = 0.72, v_limit = 0.0569)`. A design can pass at one speed and fail at another.
- After a change in the controller, generate the C code again with `scripts/generate_c.jl`.
- The pole pairs and the flux setting belong together. With four pairs, `flux_assumed = 1.0` is necessary instead of 1.03.
