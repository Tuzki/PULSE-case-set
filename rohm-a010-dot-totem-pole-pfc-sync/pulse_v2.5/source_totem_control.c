#include "pulse/software.h"

#include <math.h>
#include <stdint.h>

enum { VSET, VIN_RMS, FSW, FLINE, KP_V, KI_V, KP_I, KI_I, HF_DT, LF_DT, SYNCHRONOUS };
typedef struct {
    uint64_t tick;
    double integral, voltage_error, held_current, held_bus, x0, x1;
    double due[4], pwm_edges[2], pi, pr, modulation;
    unsigned requested[4], gate[4];
} Controller;

static void advance_pr(Controller *state, const double *p, double origin, double period) {
    static const double nodes[] = {
        .06943184420297371, .33000947820757187, .6699905217924281, .9305681557970262
    };
    static const double weights[] = {
        .1739274225687269, .3260725774312731, .3260725774312731, .1739274225687269
    };
    const double omega = 6.2831853071795864769 * p[FLINE];
    const double si = sin(omega * period);
    const double co = cos(omega * period);
    const double pi_at_start = p[KP_V] * state->voltage_error + state->integral;
    const double pi_slope = p[KI_V] * state->voltage_error;
    double x0 = co * state->x0 + (si / omega) * state->x1;
    double x1 = -omega * si * state->x0 + co * state->x1;

    for (size_t i = 0; i < sizeof(nodes) / sizeof(nodes[0]); ++i) {
        const double offset = period * nodes[i];
        const double angle = omega * (period - offset);
        const double normalized_line = sqrt(2.0) * sin(omega * (origin + offset));
        const double error = (pi_at_start + pi_slope * offset) * normalized_line - state->held_current;
        const double input_area = p[KI_I] * error * period * weights[i];
        x0 += input_area * sin(angle) / omega;
        x1 += input_area * cos(angle);
    }
    state->x0 = x0;
    state->x1 = x1;
    state->integral += pi_slope * period;
}

static void request_gate(Controller *state, size_t i, unsigned on, double now, double delay) {
    if (!on) {
        state->gate[i] = 0;
        state->due[i] = 0;
    } else if (!state->requested[i]) {
        state->due[i] = now + delay;
    }
    state->requested[i] = on;
}

static void request_high_frequency_leg(Controller *state, unsigned high, double now, double delay) {
    request_gate(state, 0, high, now, delay);
    request_gate(state, 1, !high, now, delay);
}

static void sample(Controller *state, const double *p, const double *in, double now) {
    const uint64_t tick = state->tick++;
    const uint64_t line_ticks = (uint64_t)llround(p[FSW] / p[FLINE]);
    const double period = 1.0 / p[FSW];
    if (tick) advance_pr(state, p, (double)((tick - 1) % line_ticks) * period, period);
    if (tick % 50 == 0) state->voltage_error = p[VSET] - in[0];
    state->held_current = in[1];
    state->held_bus = in[0];

    state->pi = p[KP_V] * state->voltage_error + state->integral;
    const double error = state->pi * in[2] / p[VIN_RMS] - state->held_current;
    state->pr = p[KP_I] * error + state->x1;
    const unsigned positive_half = tick % line_ticks < line_ticks / 2;
    const double bias = positive_half ? -1 : 1;
    const double mod = fmax(-1.0, fmin(1.0, 2.0 * (in[2] - state->pr) / fmax(200.0, state->held_bus) + bias));
    state->modulation = mod;
    state->pwm_edges[0] = state->pwm_edges[1] = 0;
    request_high_frequency_leg(state, mod >= 1, now, p[HF_DT]);
    if (mod > -1 && mod < 1) {
        const double inset = period * (1.0 - mod) * 0.25;
        state->pwm_edges[0] = now + inset;
        state->pwm_edges[1] = now + period - inset;
    }
    if (p[SYNCHRONOUS]) {
        request_gate(state, 2, !positive_half, now, p[LF_DT]);
        request_gate(state, 3, positive_half, now, p[LF_DT]);
    }
}

PULSE_SW_EXPORT const pulse_software_info *PULSE_SW_CALL pulse_software_describe(void) {
    static const pulse_software_info info = {
        PULSE_SOFTWARE_ABI, sizeof(pulse_software_info), sizeof(Controller), 3, 7, 11
    };
    return &info;
}

PULSE_SW_EXPORT int PULSE_SW_CALL control_step(pulse_software_call *call) {
    Controller *state = call->next_state;
    const double *p = call->parameters;
    const double now = call->time;
    const double edge = nextafter(now, INFINITY);

    if (call->trigger_flags & PULSE_SW_EXTERNAL) sample(state, p, call->inputs, now);
    if (call->trigger_flags & PULSE_SW_WAKEUP) {
        for (size_t i = 0; i < 2; ++i) {
            if (state->pwm_edges[i] > 0 && state->pwm_edges[i] <= edge) {
                state->pwm_edges[i] = 0;
                request_high_frequency_leg(state, i == 0, now, p[HF_DT]);
            }
        }
    }
    double next = INFINITY;
    for (size_t i = 0; i < 2; ++i) {
        if (state->pwm_edges[i] > now) next = fmin(next, state->pwm_edges[i]);
    }
    for (size_t i = 0; i < 4; ++i) {
        if (state->due[i] > 0 && state->due[i] <= edge) {
            state->due[i] = 0;
            state->gate[i] = state->requested[i];
        }
        call->outputs[i] = state->gate[i];
        if (state->due[i] > now) next = fmin(next, state->due[i]);
    }
    call->outputs[4] = state->pi;
    call->outputs[5] = state->pr;
    call->outputs[6] = state->modulation;
    if (isfinite(next)) call->next_delay = next - now;
    return 0;
}
