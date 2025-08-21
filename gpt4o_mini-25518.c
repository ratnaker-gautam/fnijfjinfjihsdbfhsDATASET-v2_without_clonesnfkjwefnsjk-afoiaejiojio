//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum {
    RESISTOR,
    CAPACITOR,
    VOLTAGE_SOURCE,
    NONE
} ComponentType;

typedef struct {
    ComponentType type;
    double value; // Ohms for resistors, Farads for capacitors, Volts for sources
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void add_resistor(Circuit *circuit, double resistance) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = RESISTOR;
        circuit->components[circuit->count].value = resistance;
        circuit->count++;
    } else {
        printf("Assembly line full! Can't add more components.\n");
    }
}

void add_capacitor(Circuit *circuit, double capacitance) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = CAPACITOR;
        circuit->components[circuit->count].value = capacitance;
        circuit->count++;
    } else {
        printf("Assembly line full! Can't add more components.\n");
    }
}

void add_voltage_source(Circuit *circuit, double voltage) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = VOLTAGE_SOURCE;
        circuit->components[circuit->count].value = voltage;
        circuit->count++;
    } else {
        printf("Assembly line full! Can't add more components.\n");
    }
}

void simulate_circuit(Circuit *circuit) {
    double total_resistance = 0.0;
    double voltage = 0.0;

    printf("Initiating circuit simulation...\n");
    for (int i = 0; i < circuit->count; i++) {
        switch (circuit->components[i].type) {
            case RESISTOR:
                total_resistance += circuit->components[i].value;
                printf("Resistor %d: %f Ohm\n", i + 1, circuit->components[i].value);
                break;
            case CAPACITOR:
                printf("Capacitor %d: %f Farad\n", i + 1, circuit->components[i].value);
                break;
            case VOLTAGE_SOURCE:
                voltage = circuit->components[i].value;
                printf("Voltage Source %d: %f Volt\n", i + 1, circuit->components[i].value);
                break;
            default:
                break;
        }
    }

    printf("\nSimulated Results:\n");
    printf("Total Resistance in Series: %f Ohm\n", total_resistance);
    printf("Total Voltage: %f Volt\n", voltage);
    if (total_resistance != 0) {
        double current = voltage / total_resistance;
        printf("Current flowing through the circuit: %f Ampere\n", current);
    } else {
        printf("Infinite current due to zero resistance!\n");
    }
}

void clear_circuit(Circuit *circuit) {
    circuit->count = 0;
}

int main() {
    Circuit myCircuit;
    clear_circuit(&myCircuit);

    add_voltage_source(&myCircuit, 12.0);
    add_resistor(&myCircuit, 100.0);
    add_capacitor(&myCircuit, 0.001);
    add_resistor(&myCircuit, 150.0);
    add_voltage_source(&myCircuit, 5.0);

    simulate_circuit(&myCircuit);

    return 0;
}