//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

typedef struct {
    double resistance; // in Ohms
} Resistor;

typedef struct {
    double capacitance; // in Farads
} Capacitor;

typedef struct {
    double inductance; // in Henrys
} Inductor;

typedef struct {
    double voltage; // Voltage in Volts
} VoltageSource;

typedef struct {
    double current; // Current in Amperes
} CurrentSource;

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR,
    VOLTAGE_SOURCE,
    CURRENT_SOURCE
} ComponentType;

typedef struct {
    ComponentType type;
    void* component;
} CircuitComponent;

void simulateResistor(Resistor* r, double voltage) {
    double current = voltage / r->resistance;
    printf("Resistor: V=%.2f, I=%.2f\n", voltage, current);
}

void simulateCapacitor(Capacitor* c, double voltage, double time) {
    double charge = c->capacitance * voltage;
    printf("Capacitor: V=%.2f, Q=%.2f (t=%.2f sec)\n", voltage, charge, time);
}

void simulateInductor(Inductor* l, double current, double time) {
    double magneticFlux = l->inductance * current;
    printf("Inductor: I=%.2f, Φ=%.2f (t=%.2f sec)\n", current, magneticFlux, time);
}

void simulateVoltageSource(VoltageSource* vs) {
    printf("Voltage Source: V=%.2f\n", vs->voltage);
}

void simulateCurrentSource(CurrentSource* cs) {
    printf("Current Source: I=%.2f\n", cs->current);
}

void simulateCircuit(CircuitComponent* components, int count, double voltage, double time) {
    for (int i = 0; i < count; i++) {
        CircuitComponent component = components[i];
        switch (component.type) {
            case RESISTOR:
                simulateResistor((Resistor*)component.component, voltage);
                break;
            case CAPACITOR:
                simulateCapacitor((Capacitor*)component.component, voltage, time);
                break;
            case INDUCTOR:
                simulateInductor((Inductor*)component.component, voltage / 1.0, time); // Dummy current
                break; 
            case VOLTAGE_SOURCE:
                simulateVoltageSource((VoltageSource*)component.component);
                break;
            case CURRENT_SOURCE:
                simulateCurrentSource((CurrentSource*)component.component);
                break;
            default:
                printf("Unknown component type.\n");
        }
    }
}

int main() {
    Resistor r1 = {100.0}; // 100 Ohms
    Capacitor c1 = {1e-6}; // 1 uF
    Inductor l1 = {0.01};  // 10 mH
    VoltageSource vs1 = {5.0}; // 5 V
    CurrentSource cs1 = {0.1}; // 0.1 A

    CircuitComponent components[5];

    components[0] = (CircuitComponent){RESISTOR, &r1};
    components[1] = (CircuitComponent){CAPACITOR, &c1};
    components[2] = (CircuitComponent){INDUCTOR, &l1};
    components[3] = (CircuitComponent){VOLTAGE_SOURCE, &vs1};
    components[4] = (CircuitComponent){CURRENT_SOURCE, &cs1};

    double voltage = 5.0; // Supply Voltage
    double time = 0.1;    // Simulation time in seconds

    printf("Simulating Circuit:\n");
    simulateCircuit(components, 5, voltage, time);

    return 0;
}