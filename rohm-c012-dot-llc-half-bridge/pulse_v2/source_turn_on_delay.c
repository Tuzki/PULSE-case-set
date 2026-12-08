#include "pulse/software_v25.h"

typedef struct {
    unsigned initialized;
    unsigned demand;
} DelayState;

PULSE_SW_EXPORT size_t PULSE_SW_CALL turn_on_delay_state_size(void) {
    return sizeof(DelayState);
}

/* RUN = [initialization, demand changed, timer expiry].
   EVENTS = [arm, cancel]. A changed demand takes precedence over expiry. */
PULSE_SW_EXPORT int PULSE_SW_CALL turn_on_delay(pulse_v25_call *call) {
    if (call->input_count != 1 || call->output_count != 1 || call->event_count != 2 ||
        call->state_bytes != sizeof(DelayState)) return 1;
    DelayState *state = call->next_state;
    const unsigned demand = call->inputs[0].data.boolean;
    if (!state->initialized || state->demand != demand) {
        state->initialized = 1;
        state->demand = demand;
        call->emit[demand ? 0 : 1] = 1;
        call->outputs[0].data.boolean = 0;
    } else if (demand) {
        for (size_t i = 0; i < call->trigger_count; ++i) {
            if (call->triggers[i] == 2) call->outputs[0].data.boolean = 1;
        }
    }
    return 0;
}
