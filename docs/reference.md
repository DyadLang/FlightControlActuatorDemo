# Reference data

Detailed results, model parts and tests. The [README](../README.md) gives the summary, and the [technical notes](notes.md) discuss the engineering. [`data/SOURCES.md`](../data/SOURCES.md) lists the published data and each conversion.

## Time windows

The command to close the spoiler starts at 0.05 s. The sag starts at 0.35 s, unless the name of the run gives another time.

| Window | Time | What happens |
|---|---|---|
| Acceleration | 0.05 s to 0.09 s | The motor accelerates at its current limit, at 270 V |
| Start of the sag | 0.35 s to 0.45 s | The bus goes from 270 V to 200 V in about 1 ms |
| Late in the stroke | 0.55 s until the ram slows down, at about 0.70 s | The air load and the drive power are highest |

The lowest rate covers the time from 0.09 s until the ram slows down. The longest time outside 6 V covers the whole run. A transient ends after 5 ms within the limit, so an oscillation counts as one long transient.

## Filter check with a constant-power load

The load takes 4.6 kW and increases by 5 % at 30 ms. The swing is the highest voltage less the lowest voltage.

| Run | Bus | Inductance | Swing after the step | Swing 25 ms later |
|---|---|---|---|---|
| `check_published_270V` | 270 V | 300 µH | 517.7 V | 517.6 V |
| `check_published_270V_2L` | 270 V | 600 µH | 566.6 V | 566.4 V |
| `check_published_200V` | 200 V | 300 µH | 367.6 V | 367.5 V |
| `check_published_200V_2L` | 200 V | 600 µH | 410.4 V | 410.3 V |
| `check_damped_270V` | 270 V | 300 µH | 1.6 V | 0.0 V |
| `check_damped_270V_2L` | 270 V | 600 µH | 2.5 V | 0.0 V |
| `check_damped_200V` | 200 V | 300 µH | 2.5 V | 0.0 V |
| `check_damped_200V_2L` | 200 V | 600 µH | 4.5 V | 0.0 V |

The next table shows the largest inductance with which the filter passes the check at 200 V, as a multiple of 300 µH. The generator adds damping, and the ideal bus does not. The impedance margin is the distance between the load, `V² / P` at 4.6 kW, and the highest impedance of the filter on an ideal bus. A common rule asks for 6 dB.

| Filter | Generator | Ideal bus | Impedance margin, 300 µH | Impedance margin, 600 µH |
|---|---|---|---|---|
| 25 µF and 75 µF | 4.0 | 2.5 | 8.3 dB | 3.7 dB |
| 25 µF and 75 µF, 20 % low | 3.0 | 2.0 | 6.9 dB | 2.1 dB |
| 50 µF and 80 µF, 20 % low | 3.0 | 2.0 | 6.6 dB | 1.7 dB |
| 60 µF and 60 µF, 20 % low | 3.0 | 1.5 | 4.1 dB | -1.2 dB |
| 100 µF and 200 µF, 20 % low (largest value examined) | 4.0 | 4.0 | 11.5 dB | 8.2 dB |

## Acceleration at 270 V

The drop is the largest average deviation over 1 ms. The ripple is the rest. The two peaks can occur at different times.

| Run | Deviation | Drop | Ripple | Peak power |
|---|---|---|---|---|
| `published` | 23.4 V | 5.8 V | 22.0 V | 4549 W |
| `damped` | 5.1 V | 3.9 V | 4.8 V | 4592 W |
| `published_2L` | 105.3 V | 21.8 V | 124.9 V | 3768 W |
| `slow_loop_2L` | 13.9 V | 5.5 V | 11.4 V | 4642 W |
| `series_resistor` | 17.3 V | 13.1 V | 13.1 V | 4472 W |
| `series_resistor_2L` | 19.3 V | 13.3 V | 15.9 V | 4466 W |
| `voltage_filter_2L` | 12.6 V | 4.2 V | 11.9 V | 4592 W |
| `damped_2L` | 5.7 V | 4.2 V | 4.6 V | 4592 W |
| `published_250` | 35.1 V | 6.6 V | 35.0 V | 4071 W |
| `damped_250` | 5.5 V | 4.0 V | 5.0 V | 4285 W |
| `damped_280` | 5.0 V | 3.8 V | 4.6 V | 4592 W |
| `damped_low_C` | 5.8 V | 3.9 V | 5.4 V | 4592 W |

## Full strokes

| Run | Largest deviation | Longest time outside 6 V | Ripple, late | Lowest rate | Peak current | Copper loss, late |
|---|---|---|---|---|---|---|
| `published` | 23.4 V | 10.0 ms | 0.0 V | 56.0 mm/s | 23.4 A | 46 W |
| `damped` | 5.1 V | 0.0 ms | 0.0 V | 55.9 mm/s | 22.3 A | 46 W |
| `damped_2L` | 6.2 V | 0.1 ms | 0.0 V | 55.9 mm/s | 22.3 A | 46 W |
| `sag_no_weakening` | 13.4 V | 1.6 ms | 0.0 V | 43.5 mm/s | 35.2 A | 42 W |
| `sag` | 9.7 V | 1.2 ms | 0.0 V | 56.0 mm/s | 22.4 A | 172 W |
| `sag_2L` | 15.5 V | 1.9 ms | 0.0 V | 56.0 mm/s | 22.4 A | 172 W |
| `sag_2L_low_C` | 14.6 V | 1.7 ms | 0.0 V | 56.0 mm/s | 22.4 A | 172 W |
| `cause_270V` | 6.0 V | 0.0 ms | 0.0 V | 55.9 mm/s | 22.6 A | 46 W |
| `cause_slow` | 21.7 V | 16.5 ms | 7.7 V | 55.9 mm/s | 23.0 A | 171 W |
| `cause_no_weakening` | 18.6 V | 1.7 ms | 0.0 V | 43.6 mm/s | 28.6 A | 42 W |
| `cause_half` | 17.6 V | 2.2 ms | 0.0 V | 55.9 mm/s | 22.4 A | 172 W |
| `cause_quarter` | 17.0 V | 2.0 ms | 0.0 V | 56.0 mm/s | 22.4 A | 172 W |
| `cause_higher_limit` | 22.5 V | 3.4 ms | 0.0 V | 56.1 mm/s | 24.9 A | 173 W |
| `cause_nominal_flux` | 17.8 V | 3.3 ms | 0.0 V | 55.8 mm/s | 22.4 A | 146 W |
| `cause_slow_ideal` | 17.2 V | 20.1 ms | 7.8 V | 55.6 mm/s | 22.9 A | 170 W |
| `cause_slow_202_5V` | 20.9 V | 3.9 ms | 0.0 V | 55.9 mm/s | 22.9 A | 163 W |
| `cause_flux_2_percent` | 20.2 V | 3.8 ms | 0.0 V | 55.9 mm/s | 22.6 A | 163 W |
| `cause_load_98_percent` | 21.7 V | 4.8 ms | 6.9 V | 55.9 mm/s | 23.0 A | 169 W |
| `cause_load_97_percent` | 21.6 V | 4.8 ms | 0.4 V | 55.9 mm/s | 22.7 A | 168 W |
| `cause_sensor_2kHz` | 20.3 V | 4.8 ms | 1.1 V | 55.6 mm/s | 22.9 A | 172 W |
| `cause_sensor_2kHz_load` | 20.8 V | 48.3 ms | 5.6 V | 55.1 mm/s | 23.0 A | 180 W |
| `larger` | 19.4 V | 2.8 ms | 0.0 V | 55.9 mm/s | 22.6 A | 172 W |
| `larger_late` | 18.3 V | 3.6 ms | – | 54.7 mm/s | 22.6 A | 54 W |
| `larger_cold` | 17.5 V | 3.0 ms | 0.0 V | 54.3 mm/s | 22.5 A | 129 W |
| `larger_200uF_cold` | 17.6 V | 3.4 ms | 0.0 V | 54.3 mm/s | 22.5 A | 129 W |
| `filtered` | 19.4 V | 2.7 ms | 0.0 V | 55.9 mm/s | 22.6 A | 172 W |
| `filtered_late` | 18.0 V | 5.7 ms | – | 54.4 mm/s | 22.8 A | 54 W |
| `filtered_cold` | 17.8 V | 3.4 ms | 0.0 V | 53.9 mm/s | 22.5 A | 129 W |
| `filtered_1000_late` | 17.9 V | 3.3 ms | – | 52.3 mm/s | 22.3 A | 53 W |
| `slow_nominal` | 12.0 V | 2.5 ms | 0.0 V | 55.9 mm/s | 22.5 A | 172 W |
| `slow_nominal_late` | 12.2 V | 2.0 ms | – | 54.9 mm/s | 22.4 A | 54 W |
| `slow_nominal_cold` | 11.3 V | 2.9 ms | 0.0 V | 54.3 mm/s | 22.5 A | 129 W |
| `recommended` | 12.5 V | 2.3 ms | 0.0 V | 55.9 mm/s | 22.4 A | 172 W |
| `recommended_2L` | 21.7 V | 3.0 ms | 0.0 V | 55.9 mm/s | 22.5 A | 172 W |
| `recommended_2L_low_C` | 20.1 V | 2.7 ms | 0.0 V | 55.9 mm/s | 22.5 A | 172 W |
| `recommended_filter_slow` | 22.3 V | 3.5 ms | 0.0 V | 54.2 mm/s | 22.5 A | 129 W |
| `ripple_sized_all` | 19.9 V | 56.0 ms | 7.4 V | 55.0 mm/s | 23.1 A | 179 W |
| `ripple_sized_nominal_load` | 20.1 V | 5.5 ms | 3.3 V | 55.6 mm/s | 23.0 A | 172 W |
| `ripple_sized_no_delay` | 18.0 V | 2.3 ms | 0.0 V | 55.3 mm/s | 22.5 A | 181 W |
| `ripple_sized_higher_limit` | 25.4 V | 4.2 ms | 0.0 V | 55.8 mm/s | 28.3 A | 188 W |
| `ripple_sized_fast` | 17.5 V | 2.1 ms | 0.0 V | 55.3 mm/s | 22.4 A | 181 W |
| `recommended_all` | 21.2 V | 3.4 ms | 0.0 V | 55.3 mm/s | 22.5 A | 180 W |
| `ripple_sized_ideal` | 20.1 V | 71.6 ms | 8.8 V | 54.3 mm/s | 22.8 A | 175 W |
| `ripple_sized_ideal_nominal_load` | 20.2 V | 19.1 ms | 8.9 V | 55.6 mm/s | 22.7 A | 170 W |
| `ripple_sized_ideal_no_delay` | 18.2 V | 3.1 ms | 0.0 V | 55.4 mm/s | 22.5 A | 180 W |
| `ripple_sized_ideal_higher_limit` | 23.2 V | 3.8 ms | 0.0 V | 56.0 mm/s | 28.3 A | 188 W |
| `recommended_all_ideal` | 22.5 V | 3.5 ms | 0.0 V | 55.4 mm/s | 22.5 A | 180 W |
| `ripple_sized_ideal_published_L` | 11.9 V | 61.4 ms | 8.6 V | 54.7 mm/s | 22.9 A | 178 W |
| `ripple_sized_nominal_flux` | 19.4 V | 4.5 ms | 0.0 V | 55.2 mm/s | 22.5 A | 160 W |
| `ripple_sized_flux_2_percent` | 20.6 V | 23.7 ms | 5.8 V | 55.5 mm/s | 22.8 A | 175 W |
| `ripple_sized_ideal_nominal_flux` | 20.1 V | 4.6 ms | 0.0 V | 55.4 mm/s | 22.3 A | 160 W |
| `ripple_sized_ideal_nominal_flux_hot` | 18.1 V | 22.0 ms | 8.8 V | 55.6 mm/s | 22.7 A | 234 W |
| `recommended_all_ideal_nominal_flux_hot` | 22.1 V | 2.5 ms | 0.0 V | 55.9 mm/s | 22.3 A | 236 W |
| `recommended_all_ideal_hot` | 22.6 V | 2.3 ms | 0.0 V | 54.4 mm/s | 22.5 A | 256 W |
| `recommended_all_nominal_flux` | 19.5 V | 3.1 ms | 0.0 V | 55.1 mm/s | 22.4 A | 160 W |
| `recommended_all_cold_high_flux` | 22.6 V | 3.5 ms | 0.0 V | 53.7 mm/s | 24.8 A | 135 W |
| `recommended_all_nominal_flux_cold_high_flux` | 22.6 V | 5.0 ms | 0.0 V | 50.9 mm/s | 32.0 A | 118 W |
| `ripple_sized_ideal_207_5V` | 18.5 V | 5.0 ms | 0.0 V | 55.8 mm/s | 22.5 A | 158 W |
| `ripple_sized_ideal_205V` | 19.1 V | 8.7 ms | 8.0 V | 55.8 mm/s | 22.8 A | 167 W |
| `ripple_sized_all_207_5V` | 19.7 V | 3.8 ms | 0.0 V | 55.8 mm/s | 22.6 A | 159 W |
| `ripple_sized_all_205V` | 20.1 V | 4.4 ms | 0.1 V | 55.8 mm/s | 22.7 A | 167 W |
| `ripple_sized_all_202_5V` | 20.3 V | 16.7 ms | 6.8 V | 55.7 mm/s | 22.8 A | 175 W |
| `ripple_sized_all_195V` | 19.7 V | 133.2 ms | 8.4 V | 53.4 mm/s | 23.0 A | 181 W |
| `recommended_all_195V` | 21.4 V | 3.5 ms | 0.0 V | 53.9 mm/s | 22.8 A | 186 W |
| `recommended_all_190V` | 22.4 V | 3.4 ms | 0.0 V | 52.4 mm/s | 23.3 A | 186 W |
| `recommended_2L_195V` | 23.3 V | 3.0 ms | 0.0 V | 55.2 mm/s | 22.5 A | 184 W |
| `recommended_2L_190V` | 24.9 V | 3.1 ms | 0.0 V | 53.7 mm/s | 22.5 A | 186 W |
| `low_motor_L` | 21.7 V | 3.0 ms | 0.0 V | 55.2 mm/s | 23.0 A | 185 W |
| `low_motor_L_all` | 19.9 V | 3.4 ms | 0.0 V | 54.0 mm/s | 23.0 A | 186 W |
| `recommended_sensor_2kHz_all` | 20.7 V | 3.5 ms | 0.0 V | 55.2 mm/s | 22.5 A | 180 W |
| `no_branch_fast` | 105.7 V | 361.9 ms | 20.3 V | 54.5 mm/s | 25.2 A | 149 W |
| `no_branch_resistor` | 27.7 V | 370.9 ms | 16.8 V | 51.9 mm/s | 22.4 A | 141 W |
| `no_branch_slow_loop` | 27.2 V | 363.1 ms | 29.3 V | 50.8 mm/s | 23.1 A | 145 W |
| `sag_published` | 27.4 V | 27.8 ms | 21.0 V | 55.6 mm/s | 23.5 A | 169 W |
| `voltage_filter_sag` | 167.3 V | 5.8 ms | 0.0 V | 37.9 mm/s | 59.9 A | 171 W |
| `sag_at_60ms` | 28.7 V | 2.1 ms | 0.0 V | 56.4 mm/s | 22.6 A | 172 W |
| `sag_at_100ms` | 20.9 V | 2.6 ms | 0.0 V | 55.3 mm/s | 22.5 A | 172 W |
| `sag_at_600ms` | 18.3 V | 2.6 ms | – | 55.9 mm/s | 22.5 A | 132 W |
| `sag_at_690ms` | 17.8 V | 2.6 ms | – | 55.5 mm/s | 22.5 A | 55 W |
| `sag_280V_at_100ms` | 25.4 V | 3.0 ms | 0.0 V | 55.1 mm/s | 23.1 A | 172 W |
| `sag_280V_at_690ms` | 23.3 V | 3.0 ms | – | 55.2 mm/s | 22.4 A | 54 W |
| `sag_250V_at_100ms` | 15.8 V | 2.3 ms | 0.0 V | 55.7 mm/s | 22.5 A | 172 W |
| `fast_sag_at_100ms` | 44.5 V | 2.7 ms | 0.0 V | 55.1 mm/s | 23.0 A | 172 W |
| `fast_sag_at_690ms` | 42.9 V | 2.7 ms | – | 55.2 mm/s | 22.5 A | 55 W |
| `cold` | 22.3 V | 3.1 ms | 0.0 V | 55.0 mm/s | 22.5 A | 129 W |
| `hot` | 22.3 V | 2.6 ms | 0.0 V | 55.8 mm/s | 22.5 A | 245 W |
| `cold_high_flux` | 25.4 V | 3.6 ms | 0.0 V | 54.1 mm/s | 22.6 A | 127 W |
| `cold_high_flux_nominal_setting` | 25.4 V | 5.4 ms | 0.0 V | 52.1 mm/s | 27.7 A | 116 W |
| `hot_low_flux` | 21.6 V | 2.5 ms | 0.0 V | 55.8 mm/s | 22.5 A | 248 W |
| `flux_5_percent_high` | 22.9 V | 3.5 ms | 0.0 V | 54.1 mm/s | 22.3 A | 168 W |
| `sag_3_pole_pairs` | 12.5 V | 0.9 ms | 0.0 V | 50.7 mm/s | 22.7 A | 186 W |
| `sag_4_pole_pairs` | 21.7 V | 2.5 ms | 0.0 V | 53.6 mm/s | 22.3 A | 186 W |
| `sag_4_pole_pairs_tuned` | 21.7 V | 3.2 ms | 0.0 V | 55.6 mm/s | 22.6 A | 184 W |
| `sag_6_pole_pairs` | 22.7 V | 2.6 ms | 0.0 V | 55.9 mm/s | 22.5 A | 139 W |
| `sag_ideal` | 9.9 V | 1.2 ms | 0.0 V | 56.0 mm/s | 22.4 A | 171 W |
| `sag_ideal_2L` | 19.6 V | 2.6 ms | 0.0 V | 56.0 mm/s | 22.4 A | 171 W |
| `generated_c` | 12.5 V | 2.3 ms | 0.0 V | 55.9 mm/s | 22.4 A | 172 W |

All runs in this table have twice the inductance, except `published`, `damped`, `sag`, `sag_no_weakening`, `sag_published`, `slow_nominal*`, `no_branch_resistor`, `voltage_filter_sag`, `sag_3_pole_pairs`, `sag_ideal`, `recommended` and `generated_c`. `sag_at_*`, `sag_2L_low_C`, `recommended_2L_low_C` and `hot_low_flux` also have capacitors 20 % low. The recommended design, with 100 µF, a branch of 200 µF and a sample every 0.25 ms, is in `recommended*`, `sag_at_*`, `sag_280V_*`, `sag_250V_*`, `fast_sag_*`, `cold*`, `hot*`, `flux_*`, `sag_*_pole_pairs*` and `generated_c`. `recommended_filter_slow` has this filter, a controller at 0.5 ms and a motor at −40 °C. `sag`, `sag_2L`, `sag_2L_low_C` and `sag_ideal*` have 25 µF, a branch of 75 µF and a sample every 0.05 ms. `cold` is −40 °C and `hot` is 120 °C. `ripple_sized_*` has a filter capacitor of 50 µF and a branch of 80 µF, 20 % low, twice the inductance and a sample every 0.25 ms. `ripple_sized_all` and `recommended_all` have 10 % more air load and a delay of one sample. Runs with `nominal_flux` have `flux_assumed = 1.0`, and the other runs have 1.03, except with four pole pairs. Runs with `ideal` have an ideal bus, and a voltage in the name is the depth of the sag. `low_motor_L*` has a motor inductance 10 % low. `cause_sensor_*` and `recommended_sensor_*` have a voltage sensor of 2 kHz, `cause_flux_2_percent` assumes 2 % more flux, and `*_all` has all tolerances, here with five pole pairs. `runs/run_record.json` lists the inputs of each run.

## Corrections of the second oscillation

Each value is the worst one from 1 to 4 times the published inductance, in the sag to 200 V. "Worst motor" has four pole pairs, `flux_assumed = 1.0` and capacitors 20 % low. "Load" is 10 % more air load. With "delay", each result of the outer controller acts one sample later. "All" combines them, without temperature and flux. `margin_recommended_all_cold` adds −40 °C and 2 % more flux. The runs have names such as `margin_current_load`.

Oscillation that remains late in the sag (amplitude, stable below 1 V):

| Design | Nominal | Worst motor | Load | Delay | All |
|---|---|---|---|---|---|
| 0.5 ms, no change | 7.9 V | 5.5 V | 8.0 V | 14.3 V | 9.8 V |
| 0.5 ms, voltage filter of 4000 rad/s | stable | 5.0 V | stable | 6.1 V | 10.6 V |
| 0.5 ms, limit 24.5 A | stable | stable | stable | stable | 14.0 V |
| 0.5 ms, branch of 150 µF | stable | 3.0 V | stable | stable | 2.9 V |
| 0.25 ms | stable | stable | stable | 7.4 V | 6.0 V |
| 0.05 ms | stable | stable | stable | stable | stable |
| 0.5 ms, 100 µF and 200 µF | stable | stable | stable | stable | 1.4 V |
| **0.25 ms, 100 µF and 200 µF** | stable | stable | stable | stable | stable |

Longest time outside 6 V:

| Design | Nominal | Worst motor | Load | Delay | All |
|---|---|---|---|---|---|
| 0.5 ms, no change | 18.9 ms | 99.0 ms | 69.0 ms | 378.0 ms | 383.5 ms |
| 0.5 ms, voltage filter of 4000 rad/s | 6.5 ms | 96.6 ms | 4.4 ms | 24.7 ms | 151.6 ms |
| 0.5 ms, limit 24.5 A | 4.4 ms | 5.3 ms | 4.1 ms | 10.5 ms | 36.3 ms |
| 0.5 ms, branch of 150 µF | 4.3 ms | 4.3 ms | 4.3 ms | 12.1 ms | 107.9 ms |
| 0.25 ms | 4.1 ms | 3.5 ms | 3.0 ms | 10.5 ms | 144.5 ms |
| 0.05 ms | 4.3 ms | 3.1 ms | 3.5 ms | 3.7 ms | 3.1 ms |
| 0.5 ms, 100 µF and 200 µF | 4.1 ms | 4.5 ms | 4.0 ms | 5.9 ms | 5.6 ms |
| **0.25 ms, 100 µF and 200 µF** | 5.5 ms | 4.1 ms | 3.9 ms | 4.2 ms | 4.4 ms |

Lowest ram speed in mm/s. The requirement is 54.8 mm/s with up to twice the inductance. In the column "Delay", these are dips of 2 ms to 4 ms when the bus falls:

| Design | Nominal | Worst motor | Load | Delay | All |
|---|---|---|---|---|---|
| 0.5 ms, no change | 55.8 | 54.3 | 54.6 | 52.3 | 51.0 |
| 0.5 ms, voltage filter of 4000 rad/s | 55.7 | 54.8 | 55.3 | 53.8 | 51.9 |
| 0.5 ms, limit 24.5 A | 56.1 | 55.4 | 56.0 | 54.2 | 51.7 |
| 0.5 ms, branch of 150 µF | 55.9 | 55.2 | 55.3 | 54.1 | 52.8 |
| 0.25 ms | 55.9 | 55.6 | 55.3 | 55.4 | 53.6 |
| 0.05 ms | 56.0 | 55.6 | 55.3 | 56.0 | 54.5 |
| 0.5 ms, 100 µF and 200 µF | 55.9 | 54.9 | 55.3 | 54.0 | 52.6 |
| **0.25 ms, 100 µF and 200 µF** | 55.9 | 55.6 | 55.3 | 55.3 | 54.3 |

Other changes. The controller samples every 0.5 ms if the table does not give another value:

| Run | Change | Oscillation | Longest time outside 6 V | Lowest rate |
|---|---|---|---|---|
| `margin_50_80uF` | 50 µF and a branch of 80 µF, 20 % low, at 0.25 ms, five pole pairs, 10 % more air load, one sample of delay | 7.5 V | 64.9 ms | 54.8 mm/s |
| `margin_50_80uF_ideal` | The same on an ideal bus | 9.0 V | 358.6 ms | 54.2 mm/s |
| `margin_recommended_all_cold` | Recommended design, all, −40 °C and 2 % more flux | stable | 5.7 ms | 50.2 mm/s |
| `margin_6_pole_pairs` | Six pole pairs | stable | 5.4 ms | 55.9 mm/s |
| `margin_6_pole_pairs_load` | Six pole pairs, 40 % more air load, capacitors 20 % low | 7.6 V | 107.0 ms | 51.9 mm/s |
| `margin_flux` | `flux_assumed = 1.0` | stable | 4.3 ms | 55.7 mm/s |
| `margin_speed` | Ram speed limit 2 % lower | stable | 4.5 ms | 54.8 mm/s |
| `margin_speed_load` | Ram speed limit 2 % lower, 10 % more air load | 7.5 V | 19.9 ms | 54.6 mm/s |

A ram speed limit that is 2 % lower also keeps the motor below its current limit. But the ram then has no margin to its speed requirement. With `flux_assumed = 1.0`, the motor needs less current. But with all tolerances, a motor at −40 °C with 2 % more flux is then too slow for 23 ms (`recommended_all_nominal_flux_cold_high_flux`). With 1.03, this is 4 ms. Both values are without dead time. With 1 µs, they are 252 ms and 92 ms.

## Inverter that switches

The requirement applies to the voltage with its ripple. The average over one switching period shows the slow component.

| Run | With ripple: largest deviation late in the sag | With ripple: longest time outside 6 V | Average: largest deviation late in the sag | Average: longest time outside 6 V | Ripple amplitude | Largest part from 0.3 kHz to 1.7 kHz | Lowest rate |
|---|---|---|---|---|---|---|---|
| `switching` | 7.3 V | 319.1 ms | 4.5 V | 1.5 ms | 4.4 V | 1.1 V | 56.0 mm/s |
| `switching_slow` | 9.3 V | 229.5 ms | 6.7 V | 9.0 ms | 4.6 V | 2.6 V | 55.9 mm/s |
| `switching_slow_no_dead_time` | 14.1 V | 204.8 ms | 10.9 V | 21.9 ms | 4.7 V | 7.4 V | 55.9 mm/s |
| `switching_all` | 8.4 V | 355.3 ms | 4.9 V | 2.4 ms | 5.7 V | 1.2 V | 55.4 mm/s |
| `switching_all_no_dead_time` | 7.9 V | 356.0 ms | 3.8 V | 1.9 ms | 5.7 V | 0.2 V | 55.4 mm/s |
| `switching_all_569` | 9.3 V | 363.0 ms | 6.0 V | 2.0 ms | 5.6 V | 2.5 V | 55.2 mm/s |
| `switching_all_4_pole_pairs` | 7.9 V | 366.1 ms | 3.4 V | 2.4 ms | 6.3 V | 0.1 V | 51.3 mm/s |
| `switching_all_6_pole_pairs` | 7.5 V | 305.4 ms | 4.3 V | 1.9 ms | 5.3 V | 0.5 V | 55.9 mm/s |
| `switching_all_50_80uF_nominal_flux` | 5.4 V | 3.3 ms | 3.8 V | 3.2 ms | 2.9 V | 0.4 V | 54.4 mm/s |
| `switching_all_50_80uF_nominal_flux_no_dead_time` | 5.7 V | 5.7 ms | 3.7 V | 4.5 ms | 2.8 V | 0.1 V | 55.2 mm/s |
| `recommended_switching_all_nominal_flux` | 4.4 V | 3.5 ms | 3.4 V | 3.3 ms | 1.5 V | 0.3 V | 54.4 mm/s |
| `recommended_switching_all_cold_high_flux` | 4.2 V | 3.5 ms | 3.4 V | 3.4 ms | 1.6 V | 0.3 V | 52.1 mm/s |
| `recommended_switching_all_cold_high_flux_no_dead_time` | 4.5 V | 3.8 ms | 3.5 V | 3.5 ms | 1.4 V | 0.1 V | 53.8 mm/s |
| `recommended_switching_all_nominal_flux_cold_high_flux` | 3.4 V | 3.6 ms | 2.6 V | 3.6 ms | 1.5 V | 0.2 V | 44.0 mm/s |
| `switching_all_50_80uF_fast` | 5.9 V | 2.6 ms | 4.1 V | 2.2 ms | 3.0 V | 0.8 V | 55.3 mm/s |
| `switching_all_50_80uF_fast_no_dead_time` | 5.6 V | 2.2 ms | 3.5 V | 2.1 ms | 3.0 V | 0.1 V | 55.3 mm/s |
| `switching_all_60_60uF_fast` | 5.7 V | 2.3 ms | 4.2 V | 2.2 ms | 2.5 V | 0.9 V | 55.3 mm/s |
| `switching_all_60_60uF_fast_no_dead_time` | 5.2 V | 2.2 ms | 3.5 V | 2.1 ms | 2.5 V | 0.2 V | 55.3 mm/s |
| `switching_all_60_60uF_fast_569` | 6.0 V | 2.3 ms | 4.5 V | 2.2 ms | 2.4 V | 1.1 V | 55.2 mm/s |
| `switching_all_50_80uF` | 8.4 V | 78.9 ms | 6.5 V | 15.2 ms | 3.0 V | 2.7 V | 55.3 mm/s |
| `switching_all_50_80uF_no_dead_time` | 13.1 V | 72.9 ms | 11.1 V | 65.7 ms | 3.0 V | 7.6 V | 55.0 mm/s |
| `switching_all_60_120uF` | 6.5 V | 15.8 ms | 5.1 V | 3.3 ms | 2.4 V | 1.5 V | 55.3 mm/s |
| `switching_all_60_120uF_no_dead_time` | 5.4 V | 4.5 ms | 3.7 V | 4.4 ms | 2.5 V | 0.3 V | 55.3 mm/s |
| `switching_all_60_180uF` | 5.8 V | 3.3 ms | 4.3 V | 3.2 ms | 2.3 V | 0.9 V | 55.3 mm/s |
| `switching_all_60_180uF_no_dead_time` | 5.3 V | 4.3 ms | 3.5 V | 3.3 ms | 2.4 V | 0.2 V | 55.3 mm/s |
| `switching_all_80_80uF` | 6.9 V | 11.9 ms | 5.8 V | 4.4 ms | 1.9 V | 2.0 V | 55.3 mm/s |
| `switching_all_80_80uF_no_dead_time` | 5.7 V | 5.9 ms | 4.4 V | 4.7 ms | 2.0 V | 0.9 V | 55.3 mm/s |
| `switching_all_80_160uF` | 5.3 V | 3.3 ms | 4.2 V | 3.3 ms | 1.8 V | 0.8 V | 55.3 mm/s |
| `switching_all_80_160uF_no_dead_time` | 4.8 V | 3.5 ms | 3.5 V | 3.4 ms | 1.9 V | 0.2 V | 55.3 mm/s |
| `switching_all_80_240uF` | 5.1 V | 3.3 ms | 4.0 V | 3.3 ms | 1.8 V | 0.6 V | 55.3 mm/s |
| `switching_all_80_240uF_no_dead_time` | 4.7 V | 3.5 ms | 3.4 V | 3.4 ms | 1.8 V | 0.1 V | 55.3 mm/s |
| `switching_all_100_100uF` | 5.5 V | 3.5 ms | 4.6 V | 3.5 ms | 1.6 V | 1.2 V | 55.3 mm/s |
| `switching_all_100_100uF_no_dead_time` | 4.6 V | 4.8 ms | 3.6 V | 4.7 ms | 1.6 V | 0.3 V | 55.3 mm/s |
| `switching_all_100_300uF` | 4.7 V | 3.5 ms | 3.8 V | 3.4 ms | 1.4 V | 0.5 V | 55.3 mm/s |
| `switching_all_100_300uF_no_dead_time` | 4.4 V | 3.5 ms | 3.4 V | 3.5 ms | 1.4 V | 0.1 V | 55.3 mm/s |
| `recommended_switching` | 4.5 V | 3.0 ms | 3.5 V | 2.8 ms | 1.5 V | 0.4 V | 56.0 mm/s |
| `recommended_switching_all_slow` | 4.8 V | 4.4 ms | 3.8 V | 4.4 ms | 1.5 V | 0.3 V | 54.9 mm/s |
| `recommended_switching_all` | 4.8 V | 3.4 ms | 3.9 V | 3.4 ms | 1.5 V | 0.6 V | 55.3 mm/s |
| `recommended_switching_all_no_dead_time` | 4.5 V | 3.5 ms | 3.4 V | 3.4 ms | 1.5 V | 0.1 V | 55.3 mm/s |
| `recommended_switching_all_569` | 4.8 V | 3.4 ms | 3.9 V | 3.4 ms | 1.5 V | 0.6 V | 55.1 mm/s |
| `recommended_switching_all_569_no_dead_time` | 4.4 V | 3.5 ms | 3.4 V | 3.4 ms | 1.6 V | 0.1 V | 55.0 mm/s |
| `recommended_switching_all_569_hot` | 4.6 V | 3.3 ms | 3.7 V | 3.2 ms | 1.5 V | 0.4 V | 54.6 mm/s |
| `recommended_switching_all_569_hot_no_dead_time` | 4.4 V | 3.4 ms | 3.3 V | 3.3 ms | 1.6 V | 0.1 V | 54.6 mm/s |
| `recommended_switching_all_565_hot` | 4.6 V | 3.3 ms | 3.7 V | 3.2 ms | 1.5 V | 0.4 V | 54.6 mm/s |
| `recommended_switching_all_565_hot_no_dead_time` | 4.4 V | 3.3 ms | 3.3 V | 3.3 ms | 1.5 V | 0.1 V | 54.6 mm/s |
| `recommended_switching_all_573_cold` | 4.6 V | 3.6 ms | 3.6 V | 3.5 ms | 1.6 V | 0.4 V | 55.0 mm/s |
| `recommended_switching_all_573_cold_no_dead_time` | 4.4 V | 3.7 ms | 3.4 V | 3.5 ms | 1.6 V | 0.1 V | 54.6 mm/s |
| `recommended_switching_all_4_pole_pairs` | 4.2 V | 3.5 ms | 3.1 V | 3.4 ms | 1.7 V | 0.1 V | 51.5 mm/s |
| `recommended_switching_all_4_pole_pairs_no_dead_time` | 4.6 V | 3.8 ms | 3.4 V | 3.5 ms | 1.7 V | 0.1 V | 54.5 mm/s |
| `recommended_switching_all_6_pole_pairs` | 4.5 V | 2.7 ms | 3.6 V | 2.7 ms | 1.3 V | 0.1 V | 55.9 mm/s |
| `recommended_switching_all_6_pole_pairs_no_dead_time` | 4.4 V | 3.4 ms | 3.5 V | 2.7 ms | 1.3 V | 0.0 V | 55.8 mm/s |

`switching*` has 25 µF, a branch of 75 µF and a sample every 0.05 ms, and `recommended_switching*` is the recommended design. `switching` has nominal parts. `switching_slow` has twice the inductance and a sample every 0.5 ms, and `recommended_switching` has twice the inductance and capacitors 20 % low. `*_all*` also has 10 % more air load and a delay of one sample. `573`, `569` and `565` are speed limits of 57.3, 56.9 and 56.5 mm/s. `hot` is 120 °C, `cold` is −40 °C, and `slow` samples every 0.5 ms. `switching_all_60_120uF` has a filter capacitor of 60 µF, a branch of 120 µF and a sample every 0.25 ms, and the other runs of this form have other sizes. `*_fast*` samples every 0.05 ms.

The controller calculates new duty cycles every 25 µs, and the inverter holds them, as a processor does. They belong to the angle of the rotor in the middle of the hold. The dead time is 1 µs and is not compensated. It decreases the phase voltage by 5 V at 200 V (`test/test_parts.jl`). With four pole pairs, the motor needs this voltage, and the ram is too slow. `*_no_dead_time` has no dead time, which is close to a drive that compensates it. With four pole pairs, the ram then reaches 54.5 mm/s, and it is too slow for 14 ms.

The slow component near 1.2 kHz is in the column for 0.3 kHz to 1.7 kHz too. In `switching_slow*`, the link oscillates at 1000 Hz. The current ripple increases the highest motor current to 24.9 A. This is above the 24.5 A that we permit in the averaged model.

## Size of the damping branch

Largest deviation with 2 Ω, for the acceleration at 270 V and late in the sag. The run `branch_size` in `runs/run_record.json` also has 1, 1.5 and 3 Ω.

| Capacitance | Acceleration | Acceleration, twice the inductance | Sag, twice the inductance | Sag, twice the inductance, controller at 0.5 ms |
|---|---|---|---|---|
| 25 µF | 4.1 V | 5.9 V | 15.9 V | 17.4 V |
| 40 µF | 4.1 V | 4.9 V | 3.0 V | 15.1 V |
| 50 µF | 4.0 V | 4.6 V | 3.0 V | 13.2 V |
| 75 µF | 4.0 V | 4.3 V | 3.0 V | 10.4 V |
| 100 µF | 4.0 V | 4.3 V | 3.0 V | 3.0 V |
| 125 µF | 4.0 V | 4.3 V | 3.0 V | 3.0 V |
| 150 µF | 4.0 V | 4.3 V | 3.0 V | 3.0 V |
| 200 µF | 4.0 V | 4.3 V | 3.0 V | 3.0 V |

## Parts of the model

- `PartialInputFilter`: the four pins of each filter. `InputFilter` and `DampedInputFilter` extend it.
- `GeneratorSupply`: generator, boost rectifier with its regulator, capacitor and cable, with published parameters. The sag is a test condition: the generator voltage and the reference of the regulator fall together. `AircraftSupply` is the ideal alternative.
- `InputFilter` and `DampedInputFilter`: the published filter, and the same filter with a damping branch.
- `MotorDrive`: motor, averaged inverter, sensors and a current loop that samples every 25 µs. `SwitchingMotorDrive` has an inverter that switches at 20 kHz, with a dead time. The motor and the current controller come from [ElectricDriveDemoComponents](https://github.com/DyadLang/ElectricDriveDemoComponents).
- `ScrewActuator`: ball screw with stiffness, drag and ram mass.
- `SpoilerSurface`: horn, attachment stiffness, panel and air load.
- `DigitalOuterController`: position loop, speed loop and field weakening, sampled every 0.25 ms in the recommended design. Its part `core` is replaceable: `OuterController`, or its generated C. With `next_tick = true`, each result acts one sample later. An optional `VoltageFilter` filters the link voltage for field weakening.
- `ConstantPowerLoad`: the load of the filter check.

`SpoilerActuator` is the complete actuator. Its supply, filter, controller and drive are replaceable. `SpoilerActuatorDampedFilter` has the damping branch. `SpoilerActuatorSag` adds the sag and a controller at 0.05 ms. `SpoilerActuatorRecommended` has 100 µF, a branch of 200 µF and a controller at 0.25 ms. `PublishedFilterCheck` and `DampedFilterCheck` are the usual check, and `DampedFilterCheckIdealBus` repeats it on a bus that adds no damping. `PublishedActuator`, `PublishedActuatorGeneratorBus` and `DriveTestRig` repeat published work.

## Generated C

`c/` holds the outer controller as C, generated from the Dyad component `OuterController`. After you change the controller, regenerate it:

```
julia +dyad-3.6.0 --project=. scripts/generate_c.jl
```

`SpoilerActuatorGeneratedCTransient` compiles the C and runs it in the actuator model. The largest difference in the link voltage is 0.000 V. The defaults in `c/actuator_controller_config.c` are those of the component: no field weakening, and the nominal flux. The recommended design has field weakening and assumes 3 % more flux, and the actuator model sets both. The current loop is not exported, and the code is not certified.

## Accuracy

The solver tolerances are 10⁻⁶. In the full strokes, the energy from the bus agrees with the work, the losses and the stored energy within 0.01 %. The controllers hold their references between samples. The inverter is averaged, except in the runs `switching*`.

Left out: losses of the inverter, heating over time, backlash, magnetic saturation, other loads on the bus and failure modes.

## Tests and saved runs

`SagRequirement` in `dyad/Tests` is the recommended design with the requirement in the model: it measures how long the link and the ram miss their limits. Its final values must be almost zero. The damped filter with a controller at 0.5 ms fails this test.

The environment variable `GROUP` selects one group of tests: `Generated`, `Link`, `Sag`, `Corners`, `Data`, `Switching`, `Parts` or `Code`. The groups can run at the same time. `scripts/save_runs.jl` saves the runs in groups, and `scripts/run_record.py` collects them and checks the acceptance numbers.
