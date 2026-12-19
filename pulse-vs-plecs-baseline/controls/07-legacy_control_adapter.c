#include "pulse_time.h"

#include <math.h>

int PULSE_SW_CALL control_step(pulse_software_call* call);

typedef union LegacyStateHeader {
    uint64_t invocation;
    max_align_t alignment;
} LegacyStateHeader;

static size_t state_size(void) {
    return sizeof(LegacyStateHeader) + pulse_software_describe()->state_bytes;
}

PULSE_SW_EXPORT size_t PULSE_SW_CALL legacy_periodic_step_state_size(void) {
    return state_size();
}

PULSE_SW_EXPORT size_t PULSE_SW_CALL legacy_self_step_state_size(void) {
    return state_size();
}

static double seconds(pulse_time time) {
    return (double)time.sec + (double)time.attosec * 1e-18;
}

static int set_wakeup(pulse_call* call, double duration, size_t output) {
    if (isnan(duration)) return 0;
    if (!(duration > 0 && duration < 0x1p63)) return 1;
    double integer = 0.0;
    const double fraction = modf(duration, &integer);
    const double rounded = ceil(fraction * 1e18);
    int64_t sec = (int64_t)integer;
    uint64_t atto = (uint64_t)(rounded >= 0.0 ? rounded : 0.0);
    if (atto >= PULSE_ATTOSECONDS_PER_SECOND) {
        atto -= PULSE_ATTOSECONDS_PER_SECOND;
        ++sec;
    }
    if (!sec && !atto) atto = 1;
    call->outputs[output].data.time = (pulse_time){sec, atto};
    call->emit[0] = 1;
    return 0;
}

static double read_value(pulse_v25_value value) {
    if (value.type == PULSE_V25_REAL) return value.data.real;
    if (value.type == PULSE_V25_BOOL) return value.data.boolean;
    return NAN;
}

static int run_legacy(pulse_v25_call* call, int self_triggered) {
    const pulse_software_info* info = pulse_software_describe();
    double inputs[32], parameters[32], outputs[32];
    if (call->abi_version != PULSE_SOFTWARE_V25_ABI || call->struct_size != sizeof(*call) ||
        info->abi_version != PULSE_SOFTWARE_ABI || info->struct_size != sizeof(*info) ||
        call->state_bytes != state_size() || call->input_count != info->input_count ||
        call->parameter_count != info->parameter_count || call->output_count != info->output_count + 1 ||
        call->event_count != 1 || call->outputs[info->output_count].type != PULSE_V25_TIME ||
        info->input_count > 32 || info->parameter_count > 32 || info->output_count > 32) return 1;

    const LegacyStateHeader* previous = call->previous_state;
    LegacyStateHeader* next = call->next_state;
    uint32_t flags = 0;
    for (size_t i = 0; i < call->trigger_count; ++i) {
        if (self_triggered) flags |= previous->invocation ? PULSE_SW_WAKEUP : PULSE_SW_EXTERNAL;
        else flags |= call->triggers[i] == 0 ? PULSE_SW_EXTERNAL : PULSE_SW_WAKEUP;
    }
    for (size_t i = 0; i < info->input_count; ++i) inputs[i] = read_value(call->inputs[i]);
    for (size_t i = 0; i < info->parameter_count; ++i) parameters[i] = read_value(call->parameters[i]);
    for (size_t i = 0; i < info->output_count; ++i) outputs[i] = read_value(call->outputs[i]);
    pulse_software_call legacy = {
        PULSE_SOFTWARE_ABI, sizeof(legacy), seconds(call->time), previous->invocation,
        inputs, info->input_count, parameters, info->parameter_count,
        previous + 1, next + 1, info->state_bytes, outputs, info->output_count, NAN, flags
    };
    if (control_step(&legacy) != 0) return 1;
    next->invocation = previous->invocation + 1;
    for (size_t i = 0; i < info->output_count; ++i) {
        if (!isfinite(outputs[i])) return 1;
        if (call->outputs[i].type == PULSE_V25_REAL) call->outputs[i].data.real = outputs[i];
        else if (call->outputs[i].type == PULSE_V25_BOOL && (outputs[i] == 0 || outputs[i] == 1)) {
            call->outputs[i].data.boolean = (uint32_t)outputs[i];
        } else return 1;
    }
    return set_wakeup(call, legacy.next_delay, info->output_count);
}

PULSE_SW_EXPORT int PULSE_SW_CALL legacy_periodic_step(pulse_v25_call* call) {
    return run_legacy(call, 0);
}

PULSE_SW_EXPORT int PULSE_SW_CALL legacy_self_step(pulse_v25_call* call) {
    return run_legacy(call, 1);
}
