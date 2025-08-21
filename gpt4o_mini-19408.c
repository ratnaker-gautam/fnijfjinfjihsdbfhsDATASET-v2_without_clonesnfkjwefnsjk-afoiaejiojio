//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef enum { RESISTOR, CAPACITOR, INDUCTOR, VOLTAGE_SOURCE, CURRENT_SOURCE } ComponentType;

typedef struct {
    ComponentType type;
    char name[20];
    double value; // ohms for resistors, farads for capacitors, henries for inductors, volts for voltage sources, amperes for current sources
    double voltage; // voltage across the component (for passive components)
    double current; // current through the component (for active components)
} Component;

Component circuit[MAX_COMPONENTS];
int componentCount = 0;

void addComponent(ComponentType type, const char *name, double value) {
    if (componentCount >= MAX_COMPONENTS) {
        printf("Maximum component limit reached.\n");
        return;
    }
    circuit[componentCount].type = type;
    snprintf(circuit[componentCount].name, sizeof(circuit[componentCount].name), "%s", name);
    circuit[componentCount].value = value;
    circuit[componentCount].voltage = 0;
    circuit[componentCount].current = 0;
    componentCount++;
}

void displayCircuit() {
    printf("Circuit Components:\n");
    for (int i = 0; i < componentCount; i++) {
        printf("Name: %s, Type: ", circuit[i].name);
        switch (circuit[i].type) {
            case RESISTOR:
                printf("Resistor, Value: %.2f ohms\n", circuit[i].value);
                break;
            case CAPACITOR:
                printf("Capacitor, Value: %.2f farads\n", circuit[i].value);
                break;
            case INDUCTOR:
                printf("Inductor, Value: %.2f henries\n", circuit[i].value);
                break;
            case VOLTAGE_SOURCE:
                printf("Voltage Source, Value: %.2f volts\n", circuit[i].value);
                break;
            case CURRENT_SOURCE:
                printf("Current Source, Value: %.2f amperes\n", circuit[i].value);
                break;
        }
    }
}

void simulateCircuit() {
    double totalVoltage = 0;
    double totalCurrent = 0;
    double totalResistance = 0;

    for (int i = 0; i < componentCount; i++) {
        if (circuit[i].type == VOLTAGE_SOURCE) {
            totalVoltage += circuit[i].value;
        } else if (circuit[i].type == CURRENT_SOURCE) {
            totalCurrent += circuit[i].value;
        } else if (circuit[i].type == RESISTOR) {
            totalResistance += circuit[i].value;
        }
    }

    if (totalResistance > 0) {
        double voltage = totalVoltage - (totalCurrent * totalResistance);
        printf("Total Voltage: %.2f V, Total Current: %.2f A, Total Resistance: %.2f Ohms, Voltage across resistors: %.2f V\n",
               totalVoltage, totalCurrent, totalResistance, voltage);
    } else {
        printf("No resistors to calculate voltage drop.\n");
    }
}

double calculatePower(double voltage, double current) {
    return voltage * current;
}

void operatePower() {
    for (int i = 0; i < componentCount; i++) {
        if (circuit[i].type == RESISTOR) {
            double power = calculatePower(circuit[i].voltage, circuit[i].current);
            printf("Power dissipated in resistor %s: %.2f watts\n", circuit[i].name, power);
        } else if (circuit[i].type == VOLTAGE_SOURCE) {
            double power = calculatePower(circuit[i].value, circuit[i].current);
            printf("Power supplied by voltage source %s: %.2f watts\n", circuit[i].name, power);
        } else if (circuit[i].type == CURRENT_SOURCE) {
            double power = calculatePower(circuit[i].voltage, circuit[i].value);
            printf("Power supplied by current source %s: %.2f watts\n", circuit[i].name, power);
        }
    }
}

int main() {
    addComponent(RESISTOR, "R1", 100.0);
    addComponent(CAPACITOR, "C1", 0.01);
    addComponent(INDUCTOR, "L1", 0.1);
    addComponent(VOLTAGE_SOURCE, "V1", 12.0);
    addComponent(CURRENT_SOURCE, "I1", 0.1);

    displayCircuit();
    simulateCircuit();
    operatePower();

    return 0;
}