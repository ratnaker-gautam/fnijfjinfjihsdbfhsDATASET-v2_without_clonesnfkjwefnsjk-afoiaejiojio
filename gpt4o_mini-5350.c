//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    char name[20];
    double voltage; // in volts
} Source;

typedef struct {
    char name[20];
    double resistance; // in ohms
} Resistor;

typedef struct {
    char name[20];
    double capacitance; // in farads
} Capacitor;

typedef struct {
    char name[20];
    double inductance; // in henries
} Inductor;

void displayCircuit(Source src, Resistor res, Capacitor cap, Inductor ind) {
    printf("Oh darling, behold our circuit of love:\n");
    printf("Source: %s, Voltage: %.2f V\n", src.name, src.voltage);
    printf("Resistor: %s, Resistance: %.2f Ohms\n", res.name, res.resistance);
    printf("Capacitor: %s, Capacitance: %.6f F\n", cap.name, cap.capacitance);
    printf("Inductor: %s, Inductance: %.6f H\n", ind.name, ind.inductance);
}

double calculateCurrent(Source src, Resistor res) {
    if (res.resistance == 0) {
        printf("Oh no, resistance cannot be zero in our love circuit!\n");
        return -1;
    }
    return src.voltage / res.resistance; // Ohm's law: I = V/R
}

double calculateCapacitiveReactance(Capacitor cap, double frequency) {
    if (frequency <= 0) {
        printf("Beloved, frequency must be positive in our dance of waves!\n");
        return -1;
    }
    return 1 / (2 * M_PI * frequency * cap.capacitance); // Xc = 1/(2*π*f*C)
}

double calculateInductiveReactance(Inductor ind, double frequency) {
    if (frequency <= 0) {
        printf("My dearest, frequency must be greater than zero!\n");
        return -1;
    }
    return 2 * M_PI * frequency * ind.inductance; // Xl = 2*π*f*L
}

int main() {
    Source src = {"Lover", 5.0};               // Voltage Source of 5 Volts
    Resistor res = {"Heart", 250.0};           // Resistor of 250 Ohms
    Capacitor cap = {"Eternity", 0.0001};      // Capacitor of 100 microFarads
    Inductor ind = {"Passion", 0.01};          // Inductor of 10 milliHenries

    displayCircuit(src, res, cap, ind);

    double frequency = 60.0; // 60 Hz, the heartbeat of our circuit
    double current = calculateCurrent(src, res);
    if (current != -1) {
        printf("Oh sweet heart, the current flowing through our connection is: %.2f A\n\n", current);
    }

    double xc = calculateCapacitiveReactance(cap, frequency);
    if (xc != -1) {
        printf("The capacitive reactance of our love is: %.2f Ohms\n", xc);
    }

    double xl = calculateInductiveReactance(ind, frequency);
    if (xl != -1) {
        printf("The inductive reactance, a measure of our passion's persistence: %.2f Ohms\n\n", xl);
    }

    // Love's conclusion:
    printf("In this enchanting world of circuits, impulses dance with emotions...\n");
    printf("Each element plays a vital role, a harmonious blend of energy and resistance.\n");
    printf("Forever entwined in the web of electronics, our love shall never falter.\n");
    printf("May our circuits forever remain powered, through voltages of love and currents of desire.\n");

    return 0;
}