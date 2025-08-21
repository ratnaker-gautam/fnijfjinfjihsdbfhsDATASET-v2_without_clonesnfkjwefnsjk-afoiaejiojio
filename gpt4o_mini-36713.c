//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: relaxed
#include <stdio.h>
#include <math.h>

#define PI 3.14159265

typedef struct {
    double resistance;  // Ohms
    double capacitance; // Farads
    double inductance;  // Henrys
} CircuitComponents;

double calculateImpedance(CircuitComponents comp, double frequency) {
    // Calculate the reactance of the capacitor and inductor
    double omega = 2 * PI * frequency;

    double capacitiveReactance = 1 / (omega * comp.capacitance);
    double inductiveReactance = omega * comp.inductance;

    // Calculate total impedance
    double Z_real = comp.resistance;
    double Z_imag = inductiveReactance - capacitiveReactance;

    return sqrt(Z_real * Z_real + Z_imag * Z_imag);
}

void printCircuit(CircuitComponents comp, double frequency) {
    printf("\nCircuit Configuration:\n");
    printf("Resistance (R): %.2f Ohms\n", comp.resistance);
    printf("Capacitance (C): %.6f Farads\n", comp.capacitance);
    printf("Inductance (L): %.6f Henries\n", comp.inductance);
    printf("Frequency: %.2f Hz\n", frequency);
}

int main() {
    CircuitComponents circuit;

    // Prompt user for input
    printf("Welcome to the Circuit Impedance Calculator!\n\n");

    printf("Enter the resistance (in Ohms): ");
    scanf("%lf", &circuit.resistance);

    printf("Enter the capacitance (in Farads): ");
    scanf("%lf", &circuit.capacitance);

    printf("Enter the inductance (in Henries): ");
    scanf("%lf", &circuit.inductance);

    double frequency;
    printf("Enter the frequency (in Hz): ");
    scanf("%lf", &frequency);

    // Display the circuit components
    printCircuit(circuit, frequency);

    // Calculate impedance
    double impedance = calculateImpedance(circuit, frequency);
    printf("Total impedance (Z) of the circuit: %.2f Ohms\n", impedance);

    // Calculate amplitude of current (assuming voltage input)
    double voltage;
    printf("Enter the voltage (in Volts): ");
    scanf("%lf", &voltage);

    double current = voltage / impedance;
    printf("Calculated current (I) through the circuit: %.2f Amps\n", current);

    printf("\nThank you for using the Circuit Impedance Calculator! Have a great day!\n");

    return 0;
}