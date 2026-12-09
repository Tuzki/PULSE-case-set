#include "pulse/software_v25.h"

/* RUN=[PERIOD, OFF], OUTPUTS=[GATE], EVENTS=[START_OFF]. */
PULSE_SW_EXPORT int PULSE_SW_CALL pwm_step(pulse_v25_call* call) {
    if (call->abi_version != PULSE_SOFTWARE_V25_ABI ||
        call->struct_size != sizeof(*call) || call->output_count != 1 ||
        call->event_count != 1 || call->outputs[0].type != PULSE_V25_BOOL) {
        return 1;
    }
    for (size_t i = 0; i < call->trigger_count; ++i) {
        if (call->triggers[i] == 0) {
            call->outputs[0].data.boolean = 1;
            call->emit[0] = 1;
            return 0;
        }
    }
    call->outputs[0].data.boolean = 0;
    return 0;
}
