//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265

typedef struct {
    double resistance; // Ohms
    double capacitance; // Farads
    double voltage; // Volts
} RCCircuit;

void initializeCircuit(RCCircuit *circuit, double resistance, double capacitance, double voltage) {
    circuit->resistance = resistance;
    circuit->capacitance = capacitance;
    circuit->voltage = voltage;
}

double chargeVoltage(RCCircuit *circuit, double time) {
    return circuit->voltage * (1 - exp(-time / (circuit->resistance * circuit->capacitance)));
}

double dischargeVoltage(RCCircuit *circuit, double time, double initialCharge) {
    return initialCharge * exp(-time / (circuit->resistance * circuit->capacitance));
}

void simulateCharging(RCCircuit *circuit, double simulationTime, double timeStep) {
    printf("Charging Simulation:\n");
    for (double t = 0; t <= simulationTime; t += timeStep) {
        double voltage = chargeVoltage(circuit, t);
        printf("Time: %.2f seconds, Voltage: %.2f V\n", t, voltage);
        usleep(200000); // Sleep for 200ms
    }
}

void simulateDischarging(RCCircuit *circuit, double simulationTime, double timeStep, double initialCharge) {
    printf("Discharging Simulation:\n");
    for (double t = 0; t <= simulationTime; t += timeStep) {
        double voltage = dischargeVoltage(circuit, t, initialCharge);
        printf("Time: %.2f seconds, Voltage: %.2f V\n", t, voltage);
        usleep(200000); // Sleep for 200ms
    }
}

int main() {
    RCCircuit circuit;
    double resistance, capacitance, voltage;
    int choice;
    double simulationTime, timeStep;

    printf("Welcome to the RC Circuit Simulator!\n");
    printf("Enter Resistance (Ohms): ");
    scanf("%lf", &resistance);
    printf("Enter Capacitance (Farads): ");
    scanf("%lf", &capacitance);
    printf("Enter Supply Voltage (Volts): ");
    scanf("%lf", &voltage);

    initializeCircuit(&circuit, resistance, capacitance, voltage);

    printf("Choose Simulation Type:\n");
    printf("1. Charging\n");
    printf("2. Discharging\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    printf("Enter Total Simulation Time (seconds): ");
    scanf("%lf", &simulationTime);
    printf("Enter Time Step (seconds): ");
    scanf("%lf", &timeStep);

    if (choice == 1) {
        simulateCharging(&circuit, simulationTime, timeStep);
    } else if (choice == 2) {
        // Initial voltage for discharging is the voltage across the capacitor when fully charged
        double initialCharge = chargeVoltage(&circuit, simulationTime);
        simulateDischarging(&circuit, simulationTime, timeStep, initialCharge);
    } else {
        printf("Invalid choice! Please choose 1 or 2.\n");
    }

    printf("Simulation Complete!\n");
    return 0;
}