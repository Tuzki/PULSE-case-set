#include "pulse/software.h"

#include <math.h>
#include <stdint.h>

enum { CARRIER_HZ, OUTPUT_HZ, MODULATION, DEAD_TIME };
typedef struct {
    uint64_t carrier_tick;
    double edge[3][2], enable_at[3];
    unsigned request_upper[3], leg_enabled[3];
} Inverter;

PULSE_SW_EXPORT const pulse_software_info *PULSE_SW_CALL pulse_software_describe(void) {
    static const pulse_software_info info = {
        PULSE_SOFTWARE_ABI, sizeof(pulse_software_info), sizeof(Inverter), 0, 6, 4
    };
    return &info;
}

static double crossing(double start_angle, double angle_per_period, double amplitude, unsigned rising) {
    double a = rising ? 0.0 : 0.5;
    double b = a + 0.5;
    /* The magnitude of the sinusoidal slope is below the carrier slope,
       so each half-period brackets exactly one natural PWM crossing. */
    for (unsigned i = 0; i < 52; ++i) {
        const double mid = a + (b - a) * 0.5;
        const double carrier = rising ? 4 * mid - 1 : 3 - 4 * mid;
        const double reference = amplitude * sin(start_angle + angle_per_period * mid);
        if ((carrier < reference) == rising) a = mid;
        else b = mid;
    }
    return a + (b - a) * 0.5;
}

static void request(Inverter *state, size_t leg, unsigned upper, double now, double dead_time) {
    state->request_upper[leg] = upper;
    state->leg_enabled[leg] = 0;
    state->enable_at[leg] = now + dead_time;
}

PULSE_SW_EXPORT int PULSE_SW_CALL control_step(pulse_software_call *call) {
    Inverter *state = call->next_state;
    const double *p = call->parameters;
    const double now = call->time;
    const double due = nextafter(now, INFINITY);
    if (call->trigger_flags & PULSE_SW_EXTERNAL) {
        const double period = 1.0 / p[CARRIER_HZ];
        const double two_pi = 6.2831853071795864769;
        const double angle_per_period = two_pi * p[OUTPUT_HZ] * period;
        const uint64_t line_ticks = (uint64_t)llround(p[CARRIER_HZ] / p[OUTPUT_HZ]);
        const double line_angle = (state->carrier_tick % line_ticks) * angle_per_period;
        for (size_t leg = 0; leg < 3; ++leg) {
            const double phase = line_angle + leg * (two_pi / 3);
            state->edge[leg][0] = now + period * crossing(phase, angle_per_period, p[MODULATION], 1);
            state->edge[leg][1] = now + period * crossing(phase, angle_per_period, p[MODULATION], 0);
            if (state->carrier_tick == 0) request(state, leg, 1, now, p[DEAD_TIME]);
        }
        ++state->carrier_tick;
    }
    double next = INFINITY;
    for (size_t leg = 0; leg < 3; ++leg) {
        for (size_t edge = 0; edge < 2; ++edge) {
            double *at = &state->edge[leg][edge];
            if (*at > 0 && *at <= due) {
                *at = 0;
                request(state, leg, edge == 1, now, p[DEAD_TIME]);
            }
            if (*at > now) next = fmin(next, *at);
        }
        if (state->enable_at[leg] > 0 && state->enable_at[leg] <= due) {
            state->enable_at[leg] = 0;
            state->leg_enabled[leg] = 1;
        }
        if (state->enable_at[leg] > now) next = fmin(next, state->enable_at[leg]);
        call->outputs[2 * leg] = state->leg_enabled[leg] && state->request_upper[leg];
        call->outputs[2 * leg + 1] = state->leg_enabled[leg] && !state->request_upper[leg];
    }
    if (isfinite(next)) call->next_delay = next - now;
    return 0;
}
