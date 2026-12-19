#include "pulse/software.h"

#include <math.h>

typedef struct {
    double period;
    unsigned quarter;
} Carrier;

PULSE_SW_EXPORT const pulse_software_info *PULSE_SW_CALL pulse_software_describe(void) {
    static const pulse_software_info info = {
        PULSE_SOFTWARE_ABI, sizeof(pulse_software_info), sizeof(Carrier), 1, 2, 3
    };
    return &info;
}

/* A symmetric 0–1 carrier with m=0.5. The frequency command is sampled at
   the minimum and held through the quarter, half and quarter intervals. */
PULSE_SW_EXPORT int PULSE_SW_CALL control_step(pulse_software_call *call) {
    Carrier *carrier = call->next_state;
    if (carrier->quarter == 0) {
        const double scale = fmax(call->parameters[1], fmin(call->parameters[2], call->inputs[0]));
        carrier->period = 1.0 / (call->parameters[0] * scale);
    }
    call->outputs[0] = carrier->quarter != 1;
    call->outputs[1] = !call->outputs[0];
    call->next_delay = carrier->period * (carrier->quarter == 1 ? 0.5 : 0.25);
    carrier->quarter = (carrier->quarter + 1) % 3;
    return 0;
}
