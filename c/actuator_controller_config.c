/* Default parameters of the Dyad component OuterController. They are not the settings of
 * the recommended design, which has field_weakening = true and psi_m = 1.03 * 0.0149.
 * The actuator model sets these with actuator_controller_configure. Do the same in a drive. */
#include "actuator_controller.h"

Config actuator_controller_config(void) {
    Config config = {
        .J_total = 2.774e-5,
        .Ls = 0.000225,
        .Rs = 0.25,
        .field_weakening = false,
        .i_max = 22.29,
        .k_screw = 30872.0,
        .m_max = 0.95,
        .p = 5.0,
        .psi_m = 0.0149,
        .speed_pi_Ni = 0.9,
        .speed_pi_initialization_x0 = 0.0,
        .speed_pi_wp = 1.0,
        .v_max = 0.05766,
        .voltage_filter_V0 = 270.0,
        .w_pos = 40.6,
        .w_speed = 628.3185307179587,
        .w_weakening = 1.0e6,
        .weakening_k_v = 0.98,
    };
    return config;
}

/* Sets every value that the actuator model passes. The order is that of
 * CONTROLLER_SETTINGS in dyad/Components/generated_controller.jl. */
void actuator_controller_configure(Config *config, const double *settings) {
    *config = actuator_controller_config();
    config->field_weakening = settings[0] > 0.5;
    config->w_weakening = settings[1];
    config->w_pos = settings[2];
    config->w_speed = settings[3];
    config->v_max = settings[4];
    config->i_max = settings[5];
    config->k_screw = settings[6];
    config->J_total = settings[7];
    config->p = settings[8];
    config->Rs = settings[9];
    config->Ls = settings[10];
    config->psi_m = settings[11];
    config->m_max = settings[12];
}

size_t actuator_controller_config_size(void) { return sizeof(Config); }
