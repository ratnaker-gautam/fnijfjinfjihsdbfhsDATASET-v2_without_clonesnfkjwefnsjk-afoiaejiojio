//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPONENTS 10

typedef enum {
    RESISTOR,
    CAPACITOR,
    VOLTAGE_SOURCE
} ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    float value; // Resistance in Ohms, Capacitance in Farads, Voltage in Volts
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void addComponent(Circuit *circuit, ComponentType type, const char *name, float value) {
    if (circuit->count >= MAX_COMPONENTS) {
        printf("Error: Maximum components reached!\n");
        return;
    }
    circuit->components[circuit->count].type = type;
    strncpy(circuit->components[circuit->count].name, name, sizeof(circuit->components[circuit->count].name) - 1);
    circuit->components[circuit->count].value = value;
    circuit->count++;
}

void displayCircuit(const Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        switch (circuit->components[i].type) {
            case RESISTOR:
                printf("%s (Resistor): %.2f Ohms\n", circuit->components[i].name, circuit->components[i].value);
                break;
            case CAPACITOR:
                printf("%s (Capacitor): %.2f Farads\n", circuit->components[i].name, circuit->components[i].value);
                break;
            case VOLTAGE_SOURCE:
                printf("%s (Voltage Source): %.2f Volts\n", circuit->components[i].name, circuit->components[i].value);
                break;
        }
    }
}

float calculateTotalResistance(const Circuit *circuit) {
    float totalResistance = 0.0;

    // Calculate total resistance for series connection
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == RESISTOR) {
            totalResistance += circuit->components[i].value;
        }
    }
    return totalResistance;
}

float calculateTotalVoltage(const Circuit *circuit) {
    float totalVoltage = 0.0;

    // Calculate total voltage from voltage sources
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == VOLTAGE_SOURCE) {
            totalVoltage += circuit->components[i].value;
        }
    }
    return totalVoltage;
}

void clearCircuit(Circuit *circuit) {
    circuit->count = 0;
}

int main() {
    Circuit myCircuit;
    myCircuit.count = 0;

    addComponent(&myCircuit, RESISTOR, "R1", 100.0);
    addComponent(&myCircuit, RESISTOR, "R2", 150.0);
    addComponent(&myCircuit, CAPACITOR, "C1", 0.001);
    addComponent(&myCircuit, VOLTAGE_SOURCE, "V1", 12.0);
    addComponent(&myCircuit, VOLTAGE_SOURCE, "V2", 5.0);

    displayCircuit(&myCircuit);

    float totalResistance = calculateTotalResistance(&myCircuit);
    float totalVoltage = calculateTotalVoltage(&myCircuit);

    printf("Total Resistance in Series: %.2f Ohms\n", totalResistance);
    printf("Total Voltage from Sources: %.2f Volts\n", totalVoltage);

    clearCircuit(&myCircuit);

    return 0;
}