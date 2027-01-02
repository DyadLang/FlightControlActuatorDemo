#ifndef SYNCHJULIA_actuator_controller_H
#define SYNCHJULIA_actuator_controller_H

#include "synchjulia.h"

typedef struct Config Config;

typedef struct {
double elements[2];
} NTuple2_f64;
typedef struct {
double f1;
double f2;
double f3;
double f4;
int64_t f5;
} Tuple_f64_f64_f64_f64_i64;
typedef struct {
uint64_t elements[256];
} NTuple256_u64;
typedef struct {
double f1;
int64_t f2;
} Tuple_f64_i64;
typedef struct {
double elements[1];
} NTuple1_f64;

/* mutable struct SynchToolkit.SynchRuntime.Config */
struct Config {
double J_total;
double Ls;
double Rs;
bool field_weakening;
double i_max;
double k_screw;
double m_max;
double p;
double psi_m;
double speed_pi_Ni;
double speed_pi_initialization_x0;
double speed_pi_wp;
double v_max;
double voltage_filter_V0;
double w_pos;
double w_speed;
double w_weakening;
double weakening_k_v;
};

typedef struct {
double i_d_ref;
double i_q_ref;
/* presence of i_d_ref; false means absent this tick */
bool has_i_d_ref;
/* presence of i_q_ref; false means absent this tick */
bool has_i_q_ref;
} actuator_controller_out;

typedef struct {
bool first_tick_7;
bool first_tick_8;
bool first_tick_9;
double speed_pi_I_u28_t_u29;
double voltage_filter_v_f_u28_t_u29;
double speed_pi_eI_u28_t_u29;
} actuator_controller_mem;

/* actuator_controller_step: implementation step for the in-process runtime
 * and existing callers. Takes generated value structs and returns
 * actuator_controller_out by value. C callers should use actuator_controller_step_c. */
actuator_controller_out actuator_controller_step(double x_ref, double x, double w, double v_dc, bool clock1, Config * config, actuator_controller_mem* self);

// clang-format off
/* actuator_controller_step_c: C interface. Parameters follow declaration order:
 * inputs, outputs, then state:
 *   x_ref : Float64 -> double x_ref (input value)
 *   x : Float64 -> double x (input value)
 *   w : Float64 -> double w (input value)
 *   v_dc : Float64 -> double v_dc (input value)
 *   clock1 : Bool -> bool clock1 (input value)
 *   config : SynchToolkit.SynchRuntime.Config -> Config *config (input object, by pointer)
 *   i_d_ref : Float64 -> double *i_d_ref (output, written through the pointer)
 *   i_d_ref presence -> bool *has_i_d_ref (output; false means absent this tick)
 *   i_q_ref : Float64 -> double *i_q_ref (output, written through the pointer)
 *   i_q_ref presence -> bool *has_i_q_ref (output; false means absent this tick)
 *   state -> actuator_controller_mem *self (reset with actuator_controller_reset before the first tick)
 *
 * Storage parameters (buffers, inputs read through a pointer, output and presence
 * destinations, and state) must be non-null, aligned for their type, hold the
 * stated number of elements, and remain valid until the call returns. Outputs,
 * presence flags and the state must not overlap each other or input storage.
 * The call copies buffers into the node's value types, runs actuator_controller_step
 * once, and copies present outputs back. The adapter retains no buffer pointers.
 * A clocked output's presence flag is always written; its payload only when
 * present. An absent tick leaves the destination unchanged.
 * Object inputs preserve identity and mutability.
 * The node may dereference, modify or retain signal pointers and object references,
 * including those inside aggregates. Their referents must remain valid for those
 * accesses, which must also obey the non-overlap requirements above.
 */
// clang-format on
void actuator_controller_step_c(double x_ref, double x, double w, double v_dc, bool clock1, Config * config, double * i_d_ref, bool * has_i_d_ref, double * i_q_ref, bool * has_i_q_ref, actuator_controller_mem * self);

void actuator_controller_reset(actuator_controller_mem* self);
extern const size_t actuator_controller_state_size;
#endif // SYNCHJULIA_actuator_controller_H
