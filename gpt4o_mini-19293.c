//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMPONENTS 100
#define MAX_NAME_LENGTH 30

typedef enum {
    COMPONENT_TYPE_RESISTOR,
    COMPONENT_TYPE_BATTERY
} ComponentType;

typedef struct {
    ComponentType type;
    char name[MAX_NAME_LENGTH];
    union {
        double resistance; // For resistors
        double voltage;    // For batteries
    };
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int count;
} Circuit;

void add_resistor(Circuit *circuit, const char *name, double resistance) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = COMPONENT_TYPE_RESISTOR;
        strcpy(circuit->components[circuit->count].name, name);
        circuit->components[circuit->count].resistance = resistance;
        circuit->count++;
    } else {
        printf("Circuit is full! Cannot add more components.\n");
    }
}

void add_battery(Circuit *circuit, const char *name, double voltage) {
    if (circuit->count < MAX_COMPONENTS) {
        circuit->components[circuit->count].type = COMPONENT_TYPE_BATTERY;
        strcpy(circuit->components[circuit->count].name, name);
        circuit->components[circuit->count].voltage = voltage;
        circuit->count++;
    } else {
        printf("Circuit is full! Cannot add more components.\n");
    }
}

double calculate_total_resistance(Circuit *circuit) {
    double total_resistance = 0.0;
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == COMPONENT_TYPE_RESISTOR) {
            total_resistance += circuit->components[i].resistance;
        }
    }
    return total_resistance;
}

void display_circuit(Circuit *circuit) {
    printf("Circuit Components:\n");
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == COMPONENT_TYPE_RESISTOR) {
            printf("Resistor: Name = %s, Resistance = %.2f Ohms\n", 
                    circuit->components[i].name, 
                    circuit->components[i].resistance);
        } else if (circuit->components[i].type == COMPONENT_TYPE_BATTERY) {
            printf("Battery: Name = %s, Voltage = %.2f Volts\n", 
                    circuit->components[i].name, 
                    circuit->components[i].voltage);
        }
    }
}

double calculate_voltage_across_resistor(Circuit *circuit, const char *resistor_name, double total_voltage) {
    for (int i = 0; i < circuit->count; i++) {
        if (circuit->components[i].type == COMPONENT_TYPE_RESISTOR && 
            strcmp(circuit->components[i].name, resistor_name) == 0) {
            double total_resistance = calculate_total_resistance(circuit);
            return total_voltage * (circuit->components[i].resistance / total_resistance);
        }
    }
    printf("Resistor %s not found in the circuit.\n", resistor_name);
    return -1;
}

int main() {
    Circuit myCircuit;
    myCircuit.count = 0;

    add_resistor(&myCircuit, "R1", 100.0);
    add_resistor(&myCircuit, "R2", 200.0);
    add_battery(&myCircuit, "V1", 12.0);

    display_circuit(&myCircuit);

    double total_resistance = calculate_total_resistance(&myCircuit);
    printf("Total Resistance = %.2f Ohms\n", total_resistance);

    double voltage_R1 = calculate_voltage_across_resistor(&myCircuit, "R1", 12.0);
    if (voltage_R1 >= 0) {
        printf("Voltage across R1: %.2f Volts\n", voltage_R1);
    }

    double voltage_R2 = calculate_voltage_across_resistor(&myCircuit, "R2", 12.0);
    if (voltage_R2 >= 0) {
        printf("Voltage across R2: %.2f Volts\n", voltage_R2);
    }

    return 0;
}