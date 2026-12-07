#include "pulse/software.h"
#include <math.h>
#include <stdint.h>
typedef struct Controller {
    uint64_t tick;
    double integral_v, voltage_error;
    double voltage_adc, current_adc, denominator_adc;
    double pr0, pr1, modulation;
    unsigned pwm_on, phase, negative_half_cycle;
} Controller;
enum { IDLE=0, FALLING_CARRIER=1, RISING_CARRIER=2 };
static const double PERIOD=.00002;
static const double LINE_OMEGA=314.15926535897933;
static const double VOLTAGE_KP=.099999999999999992;
static const double VOLTAGE_KI=5;
static const double CURRENT_KP=25;
/* The 50 Hz source in netlist.md starts its positive half-cycle at tick 0. */
enum { TICKS_PER_LINE_HALF_CYCLE=500 };

static void advance_pr(Controller *s, uint64_t previous_tick) {
    static const double nodes[4] = {
        .06943184420297371, .33000947820757187, .6699905217924281, .9305681557970262
    };
    static const double weights[4] = {
        .1739274225687269, .3260725774312731, .3260725774312731, .1739274225687269
    };
    const double start = (double)(previous_tick % (2*TICKS_PER_LINE_HALF_CYCLE))*PERIOD;
    const double pi_start = VOLTAGE_KP*s->voltage_error+s->integral_v;
    const double pi_slope = VOLTAGE_KI*s->voltage_error;
    const double sine = sin(LINE_OMEGA*PERIOD);
    const double cosine = cos(LINE_OMEGA*PERIOD);
    double x0 = cosine*s->pr0+(sine/LINE_OMEGA)*s->pr1;
    double x1 = -LINE_OMEGA*sine*s->pr0+cosine*s->pr1;

    /* The ADCs hold across this interval. The voltage PI ramps and its
       product with the normalized line sine continuously drives the PR.
       Integrate the resonator's forced response using Gauss-Legendre nodes. */
    for (int j = 0; j < 4; ++j) {
        const double offset = PERIOD*nodes[j];
        const double angle = LINE_OMEGA*(PERIOD-offset);
        const double reference = (pi_start+pi_slope*offset)*sin(LINE_OMEGA*(start+offset));
        const double forcing = CURRENT_KP*(reference-s->current_adc);
        const double area = PERIOD*weights[j]*forcing;
        x0 += area*sin(angle)/LINE_OMEGA;
        x1 += area*cos(angle);
    }
    s->pr0 = x0;
    s->pr1 = x1;
    s->integral_v += pi_slope*PERIOD;
}
PULSE_SW_EXPORT const pulse_software_info *PULSE_SW_CALL pulse_software_describe(void) {
    static const pulse_software_info info={PULSE_SOFTWARE_ABI,sizeof(pulse_software_info),sizeof(Controller),3,1,0};
    return &info;
}
PULSE_SW_EXPORT int PULSE_SW_CALL control_step(pulse_software_call *c) {
    const Controller *old=(const Controller*)c->previous_state;
    Controller *s=(Controller*)c->next_state;
    *s=*old;
    if(c->trigger_flags & PULSE_SW_EXTERNAL) {
        uint64_t k=s->tick;
        /* At a line zero, select the half-cycle that starts on this tick.
           Carrier wakeups reuse its polarity until the next control tick. */
        s->negative_half_cycle=(k/TICKS_PER_LINE_HALF_CYCLE)%2;
        if(k) advance_pr(s,k-1);
        if(k%50==0)s->voltage_adc=c->inputs[0];
        if(k%2==0) {
            s->current_adc=c->inputs[1];
            s->denominator_adc=c->inputs[0];
        }
        s->voltage_error=500-s->voltage_adc;
        double pi=VOLTAGE_KP*s->voltage_error+s->integral_v;
        double normalized=.0070710678118654753*c->inputs[2];
        double error=pi*normalized-s->current_adc;
        double forcing=CURRENT_KP*error;
        double denominator=fmax(200,s->denominator_adc);
        double bias=s->negative_half_cycle?1:-1;
        s->modulation=2*(c->inputs[2]-forcing-s->pr1)/denominator+bias;
        s->pwm_on=s->modulation>=1;
        s->phase=IDLE;
        if(s->modulation>-1&&s->modulation<1) {
            s->phase=FALLING_CARRIER;
            c->next_delay=(1-s->modulation)/200000;
        }
        s->tick=k+1;
    } else if(c->trigger_flags & PULSE_SW_WAKEUP) {
        if(s->phase==FALLING_CARRIER) {
            s->pwm_on=1;s->phase=RISING_CARRIER;
            c->next_delay=(1+s->modulation)/100000;
        } else if(s->phase==RISING_CARRIER) {
            s->pwm_on=0;s->phase=IDLE;
        } else return 2;
    }
    c->outputs[0]=s->negative_half_cycle?s->pwm_on:!s->pwm_on;
    return 0;
}
