//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 100
#define NAME_LENGTH 20

typedef enum { Resistor, Capacitor, Inductor, VoltageSource, CurrentSource } ComponentType;

typedef struct {
    char name[NAME_LENGTH];
    ComponentType type;
    union {
        struct {
            double resistance; // in ohms
        } resistor;
        struct {
            double capacitance; // in farads
        } capacitor;
        struct {
            double inductance; // in henries
        } inductor;
        struct {
            double voltage; // in volts
        } voltageSource;
        struct {
            double current; // in amps
        } currentSource;
    } properties;
} Component;

Component circuit[MAX_COMPONENTS];
int componentCount = 0;

void addResistor(char *name, double resistance) {
    if (componentCount < MAX_COMPONENTS) {
        strcpy(circuit[componentCount].name, name);
        circuit[componentCount].type = Resistor;
        circuit[componentCount].properties.resistor.resistance = resistance;
        componentCount++;
    } else {
        printf("Cannot add more components\n");
    }
}

void addCapacitor(char *name, double capacitance) {
    if (componentCount < MAX_COMPONENTS) {
        strcpy(circuit[componentCount].name, name);
        circuit[componentCount].type = Capacitor;
        circuit[componentCount].properties.capacitor.capacitance = capacitance;
        componentCount++;
    } else {
        printf("Cannot add more components\n");
    }
}

void addInductor(char *name, double inductance) {
    if (componentCount < MAX_COMPONENTS) {
        strcpy(circuit[componentCount].name, name);
        circuit[componentCount].type = Inductor;
        circuit[componentCount].properties.inductor.inductance = inductance;
        componentCount++;
    } else {
        printf("Cannot add more components\n");
    }
}

void addVoltageSource(char *name, double voltage) {
    if (componentCount < MAX_COMPONENTS) {
        strcpy(circuit[componentCount].name, name);
        circuit[componentCount].type = VoltageSource;
        circuit[componentCount].properties.voltageSource.voltage = voltage;
        componentCount++;
    } else {
        printf("Cannot add more components\n");
    }
}

void addCurrentSource(char *name, double current) {
    if (componentCount < MAX_COMPONENTS) {
        strcpy(circuit[componentCount].name, name);
        circuit[componentCount].type = CurrentSource;
        circuit[componentCount].properties.currentSource.current = current;
        componentCount++;
    } else {
        printf("Cannot add more components\n");
    }
}

void printCircuit() {
    printf("Circuit Components:\n");
    for (int i = 0; i < componentCount; i++) {
        printf("Component %d: %s, Type: ", i + 1, circuit[i].name);
        switch (circuit[i].type) {
            case Resistor:
                printf("Resistor, Resistance: %.2f Ohms\n", circuit[i].properties.resistor.resistance);
                break;
            case Capacitor:
                printf("Capacitor, Capacitance: %.2f Farads\n", circuit[i].properties.capacitor.capacitance);
                break;
            case Inductor:
                printf("Inductor, Inductance: %.2f Henries\n", circuit[i].properties.inductor.inductance);
                break;
            case VoltageSource:
                printf("Voltage Source, Voltage: %.2f Volts\n", circuit[i].properties.voltageSource.voltage);
                break;
            case CurrentSource:
                printf("Current Source, Current: %.2f Amps\n", circuit[i].properties.currentSource.current);
                break;
        }
    }
}

int main() {
    addResistor("R1", 100.0);
    addCapacitor("C1", 0.001);
    addInductor("L1", 0.01);
    addVoltageSource("V1", 12.0);
    addCurrentSource("I1", 2.0);

    printCircuit();

    return 0;
}