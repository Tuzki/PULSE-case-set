#include "pulse/software_v25.h"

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

static double seconds(pulse_v25_time time) {
    const uint64_t words[] = {time.subtick, time.tick, (uint64_t)time.whole};
    const int top = words[2] ? 2 : words[1] ? 1 : 0;
    int bits = 0;
    for (uint64_t word = words[top]; word; word >>= 1) ++bits;
    const int discard = 64 * top + bits - 53;
    if (discard <= 0) return ldexp((double)words[0], -128);

    const int index = discard / 64;
    const int shift = discard % 64;
    uint64_t significant = words[index] >> shift;
    if (shift && index < top) significant |= words[index + 1] << (64 - shift);
    const int round_index = (discard - 1) / 64;
    const uint64_t half = UINT64_C(1) << ((discard - 1) % 64);
    if (words[round_index] & half) {
        int tail = (words[round_index] & (half - 1)) != 0;
        for (int i = 0; i < round_index; ++i) tail |= words[i] != 0;
        if (tail || (significant & 1)) ++significant;
    }
    return ldexp((double)significant, discard - 128);
}

static int set_wakeup(pulse_v25_call* call, double duration, size_t output) {
    if (isnan(duration)) return 0;
    if (!(duration > 0 && duration < 0x1p63)) return 1;
    double whole, high, low;
    const double fraction = modf(duration, &whole);
    const double lower = modf(ldexp(fraction, 64), &high);
    const double tail = modf(ldexp(lower, 64), &low);
    pulse_v25_time time = {(int64_t)whole, (uint64_t)high, (uint64_t)low};
    if (tail > 0.5 || (tail == 0.5 && (time.subtick & 1))) {
        if (++time.subtick == 0 && ++time.tick == 0) ++time.whole;
    }
    if (!time.whole && !time.tick && !time.subtick) return 1;
    call->outputs[output].data.time = time;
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
