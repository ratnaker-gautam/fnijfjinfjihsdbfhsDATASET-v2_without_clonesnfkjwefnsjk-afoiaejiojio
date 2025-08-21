//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define RC 10000.0 // resistance in ohms

typedef struct {
    double voltage;
    double capacitance;
    double timeConstant;
} capacitor_t;

typedef struct {
    double resistance;
    capacitor_t cap;
} rc_filter_t;

void updateCapacitor(capacitor_t *cap, double inputVoltage, double timeStep) {
    double charge = inputVoltage - cap->voltage;
    double time = timeStep;

    if (charge != 0.0) {
        double timeConstant = cap->timeConstant;
        double timeToCharge = timeConstant / charge;

        if (time < timeToCharge) {
            cap->voltage += charge * time / timeConstant;
            time += timeStep;
        } else {
            cap->voltage = inputVoltage;
        }

        timeStep = timeToCharge - time;
    }
}

void simulateRCFilter(rc_filter_t *filter, double inputVoltage, double timeStep, int steps) {
    int i;
    double time = 0.0;

    for (i = 0; i < steps; i++) {
        updateCapacitor(&filter->cap, inputVoltage, timeStep);
        time += timeStep;
        printf("Step %d: %lf volts\n", i, filter->cap.voltage);
    }
}

int main() {
    rc_filter_t filter;
    filter.resistance = 1000.0;
    filter.cap.capacitance = 1.0 / (2.0 * PI * RC);
    filter.cap.timeConstant = 1.0 / (2.0 * PI * RC * filter.cap.capacitance);

    double inputVoltage = 1.0;
    double timeStep = 0.001;
    int steps = 100;

    simulateRCFilter(&filter, inputVoltage, timeStep, steps);

    return 0;
}