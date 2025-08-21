//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define TIME_STEP 0.01  // Time step for simulation
#define TOTAL_TIME 10.0 // Total time of simulation

// Structure to hold circuit properties
typedef struct {
    double resistance; // Ohms
    double capacitance; // Farads
    double inductance; // Henries
    double voltage; // Input voltage
} Circuit;

// Function to update circuit behavior over time
void simulateCircuit(Circuit circuit) {
    double time;
    double current = 0.0; // Current in Amperes
    double voltageAcrossCapacitor = 0.0; // Voltage across capacitor
    double voltageAcrossInductor = 0.0; // Voltage across inductor
    double derivativeCurrent;

    printf("Time(s)\tCurrent(A)\tVoltage Across Capacitor(V)\tVoltage Across Inductor(V)\n");

    for (time = 0; time <= TOTAL_TIME; time += TIME_STEP) {
        // Calculate the voltage across the capacitor and inductor
        voltageAcrossCapacitor = current * circuit.resistance;
        voltageAcrossInductor = circuit.voltage - voltageAcrossCapacitor;

        // By KVL: voltage = V_R + V_C + V_L
        // V_L = L * (di/dt) -> di/dt = (V_L / L)
        derivativeCurrent = (voltageAcrossInductor / circuit.inductance);

        // Update current using Euler's method
        current += derivativeCurrent * TIME_STEP;

        // Calculate voltage across the capacitor again
        voltageAcrossCapacitor = circuit.capacitance * (current / TIME_STEP);

        // Print results
        printf("%.2f\t%.4f\t%.4f\t%.4f\n", time, current, voltageAcrossCapacitor, voltageAcrossInductor);
    }
}

int main() {
    Circuit circuit;

    // Initialize circuit parameters
    circuit.resistance = 10.0;   // 10 ohms
    circuit.capacitance = 0.001;  // 1 mF
    circuit.inductance = 0.1;     // 0.1 H
    circuit.voltage = 5.0;        // 5 volts

    // Start simulation
    simulateCircuit(circuit);

    return 0;
}