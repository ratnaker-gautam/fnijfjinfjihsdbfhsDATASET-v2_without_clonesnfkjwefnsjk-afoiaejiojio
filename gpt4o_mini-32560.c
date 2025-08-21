//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Circuit Element Structure
typedef struct {
    char type[20];  // Type of Circuit Element (Resistor, Capacitor, LED)
    double value;   // Value of the element (Ohms, Farads, etc.)
} CircuitElement;

// Function Prototypes
void displayCircuit(CircuitElement* circuit, int numElements);
double calculateTotalResistance(CircuitElement* circuit, int numElements);
void simulateLedGlow(CircuitElement led, double voltage);

int main() {
    // Welcome Message
    printf("🎉 Welcome to the Cheerful Circuit Simulator! 🎉\n");
    printf("Let's build some circuits and make them glow!\n\n");

    // Creating an array of circuit elements
    int numElements = 5;
    CircuitElement circuit[5] = {
        {"Resistor", 100.0}, // 100 Ohm Resistor
        {"Capacitor", 0.001}, // 0.001 Farad Capacitor
        {"Resistor", 200.0}, // 200 Ohm Resistor
        {"LED", 2.0}, // LED with 2V forward voltage
        {"Capacitor", 0.001}  // Another 0.001 Farad Capacitor
    };

    // Displaying the circuit information
    displayCircuit(circuit, numElements);

    // Calculating total resistance in series
    double totalResistance = calculateTotalResistance(circuit, numElements);
    printf("\nTotal Resistance of the Circuit: %.2f Ohms 🌈\n", totalResistance);

    // Simulate LED glow with a hypothetical voltage
    double voltage = 5.0; // Let's say we have a 5V power source
    printf("Let’s see if the LED glows with a %.2fV supply... 🌟\n", voltage);
    simulateLedGlow(circuit[3], voltage);

    // Farewell Message
    printf("\n✨ Thank you for simulating with us! Keep creating and having fun! ✨\n");
    
    return 0;
}

// Function to display circuit elements
void displayCircuit(CircuitElement* circuit, int numElements) {
    printf("🛠️ Circuit Elements:\n");
    for (int i = 0; i < numElements; i++) {
        printf("Element %d: Type: %s, Value: %.3f\n", i + 1, circuit[i].type, circuit[i].value);
    }
    printf("----------------------------------------------------\n");
}

// Function to calculate total resistance for resistors in series
double calculateTotalResistance(CircuitElement* circuit, int numElements) {
    double totalResistance = 0.0;
    for (int i = 0; i < numElements; i++) {
        if (strcmp(circuit[i].type, "Resistor") == 0) {
            totalResistance += circuit[i].value;
        }
    }
    return totalResistance;
}

// Function to simulate LED glow
void simulateLedGlow(CircuitElement led, double voltage) {
    if (strcmp(led.type, "LED") == 0) {
        if (voltage >= led.value) {
            printf("🎆 The LED is GLOWING! It's a wonderful sight! 🎆\n");
        } else {
            printf("😢 The LED is not glowing. Increase the voltage, please! 😢\n");
        }
    } else {
        printf("This is not an LED! 🌈\n");
    }
}