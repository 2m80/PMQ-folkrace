#ifndef PID_H
#define PID_H

struct PID {
    float p, i, d;
    float integral = 0.0;
    float previousError = 0.0;
    float integralClamp;
    float lastOutput;

    PID(float p_, float i_, float d_, float integralClamp_)
        : p(p_), i(i_), d(d_), integralClamp(integralClamp_) {}

    float tick(float target, float value, float deltaTime);

    void resetIntegral();
    void pCal(float p_);
    void iCal(float i_);
    void dCal(float d_);
};

#endif