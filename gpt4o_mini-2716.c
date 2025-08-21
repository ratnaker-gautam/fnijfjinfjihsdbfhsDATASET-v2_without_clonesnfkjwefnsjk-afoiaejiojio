//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum { RESISTOR, CAPACITOR, INDUCTOR } ComponentType;

typedef struct {
    ComponentType type;
    char name[10];
    double value; // in Ohms for Resistors, Farads for Capacitors, and Henrys for Inductors
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
} Circuit;

void addComponent(Circuit *circuit, ComponentType type, const char *name, double value) {
    if (circuit->componentCount < MAX_COMPONENTS) {
        circuit->components[circuit->componentCount].type = type;
        snprintf(circuit->components[circuit->componentCount].name, 10, "%s", name);
        circuit->components[circuit->componentCount].value = value;
        circuit->componentCount++;
    } else {
        printf("Circuit is full! Cannot add more components.\n");
    }
}

void simulateCircuit(const Circuit *circuit, double frequency) {
    printf("\nSimulating circuit at %.2f Hz:\n", frequency);

    // using basic calculations: Z = R + j*X (X = 1/(2*pi*f*C) for Capacitors, X = j*2*pi*f*L for Inductors)
    double impedanceReal = 0.0;
    double impedanceImaginary = 0.0;

    for (int i = 0; i < circuit->componentCount; i++) {
        Component comp = circuit->components[i];
        switch (comp.type) {
            case RESISTOR:
                impedanceReal += comp.value;
                break;
            case CAPACITOR:
                impedanceImaginary -= 1.0 / (2 * M_PI * frequency * comp.value);
                break;
            case INDUCTOR:
                impedanceImaginary += 2 * M_PI * frequency * comp.value;
                break;
        }
    }

    printf("Total Impedance: %.2f + j%.2f ohms\n", impedanceReal, impedanceImaginary);
    double magnitude = sqrt(impedanceReal * impedanceReal + impedanceImaginary * impedanceImaginary);
    printf("Magnitude: %.2f ohms\n", magnitude);
    double phaseAngle = atan2(impedanceImaginary, impedanceReal) * (180 / M_PI);
    printf("Phase Angle: %.2f degrees\n", phaseAngle);
}

void displayCircuit(const Circuit *circuit) {
    printf("\nCircuit Components:\n");
    for (int i = 0; i < circuit->componentCount; i++) {
        Component comp = circuit->components[i];
        const char *typeName = (comp.type == RESISTOR) ? "Resistor" : 
                               (comp.type == CAPACITOR) ? "Capacitor" : "Inductor";
        printf("%s - %s: %.2f\n", typeName, comp.name, comp.value);
    }
}

int main() {
    Circuit myCircuit;
    myCircuit.componentCount = 0;

    // Add components to the circuit
    addComponent(&myCircuit, RESISTOR, "R1", 100.0); // 100 Ohms
    addComponent(&myCircuit, CAPACITOR, "C1", 1e-6); // 1 microfarad
    addComponent(&myCircuit, INDUCTOR, "L1", 0.01); // 10 millihenry

    // Display the circuit components
    displayCircuit(&myCircuit);

    // Simulate the circuit at a certain frequency
    double frequency = 1000; // 1 kHz
    simulateCircuit(&myCircuit, frequency);

    return 0;
}