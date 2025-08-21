//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR
} ComponentType;

typedef struct {
    ComponentType type;
    float value; // in ohms for resistors, farads for capacitors, henries for inductors
    char name[20];
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void add_component(Circuit *circuit, ComponentType type, float value, const char *name) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Circuit is full!\n");
        return;
    }
    circuit->components[circuit->count].type = type;
    circuit->components[circuit->count].value = value;
    strncpy(circuit->components[circuit->count].name, name, sizeof(circuit->components[circuit->count].name) - 1);
    circuit->components[circuit->count].name[sizeof(circuit->components[circuit->count].name) - 1] = '\0';
    circuit->count++;
}

void display_circuit(const Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        switch (circuit->components[i].type) {
            case RESISTOR:
                printf("Resistor: %s, Value: %.2f Ohms\n", circuit->components[i].name, circuit->components[i].value);
                break;
            case CAPACITOR:
                printf("Capacitor: %s, Value: %.2f Farads\n", circuit->components[i].name, circuit->components[i].value);
                break;
            case INDUCTOR:
                printf("Inductor: %s, Value: %.2f Henries\n", circuit->components[i].name, circuit->components[i].value);
                break;
            default:
                break;
        }
    }
}

float calculate_total_resistance(const Circuit *circuit) {
    float total = 0.0f;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

float calculate_total_capacitance(const Circuit *circuit) {
    float total = 0.0f;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == CAPACITOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

float calculate_total_inductance(const Circuit *circuit) {
    float total = 0.0f;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == INDUCTOR) {
            total += circuit->components[i].value;
        }
    }
    return total;
}

int main() {
    Circuit myCircuit;
    myCircuit.count = 0;

    add_component(&myCircuit, RESISTOR, 100.0, "R1");
    add_component(&myCircuit, RESISTOR, 150.0, "R2");
    add_component(&myCircuit, CAPACITOR, 0.001, "C1");
    add_component(&myCircuit, INDUCTOR, 0.5, "L1");
    
    display_circuit(&myCircuit);

    float totalResistance = calculate_total_resistance(&myCircuit);
    float totalCapacitance = calculate_total_capacitance(&myCircuit);
    float totalInductance = calculate_total_inductance(&myCircuit);

    printf("\nTotal Resistance: %.2f Ohms\n", totalResistance);
    printf("Total Capacitance: %.6f Farads\n", totalCapacitance);
    printf("Total Inductance: %.2f Henries\n", totalInductance);

    return 0;
}