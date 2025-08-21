//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_DEVICES 100
#define MAX_NAME_LEN 20

typedef enum { RESISTOR, CAPACITOR, INDUCTOR } DeviceType;

typedef struct {
    char name[MAX_NAME_LEN];
    DeviceType type;
    float value; // Ohms for resistor, Farads for capacitor, Henrys for inductor
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int count;
} Circuit;

void initializeCircuit(Circuit* circuit) {
    circuit->count = 0;
}

void addDevice(Circuit* circuit, const char* name, DeviceType type, float value) {
    if (circuit->count < MAX_DEVICES) {
        strncpy(circuit->devices[circuit->count].name, name, MAX_NAME_LEN);
        circuit->devices[circuit->count].type = type;
        circuit->devices[circuit->count].value = value;
        circuit->count++;
    } else {
        printf("Circuit is full, cannot add more devices.\n");
    }
}

void displayCircuit(const Circuit* circuit) {
    printf("Circuit contains %d devices:\n", circuit->count);
    for (int i = 0; i < circuit->count; i++) {
        const Device* device = &circuit->devices[i];
        switch (device->type) {
            case RESISTOR:
                printf("Device %d: Resistor, Name: %s, Value: %.2f Ohms\n", i + 1, device->name, device->value);
                break;
            case CAPACITOR:
                printf("Device %d: Capacitor, Name: %s, Value: %.2f Farads\n", i + 1, device->name, device->value);
                break;
            case INDUCTOR:
                printf("Device %d: Inductor, Name: %s, Value: %.2f Henrys\n", i + 1, device->name, device->value);
                break;
        }
    }
}

float calculateImpedance(const Circuit* circuit) {
    float totalReal = 0.0;
    float totalImaginary = 0.0;

    for (int i = 0; i < circuit->count; i++) {
        const Device* device = &circuit->devices[i];
        switch (device->type) {
            case RESISTOR:
                totalReal += device->value;
                break;
            case CAPACITOR:
                totalImaginary -= 1.0 / (2 * M_PI * 50.0 * device->value); // at 50Hz
                break;
            case INDUCTOR:
                totalImaginary += 2 * M_PI * 50.0 * device->value; // at 50Hz
                break;
        }
    }

    return sqrt(totalReal * totalReal + totalImaginary * totalImaginary);
}

void simulateCircuit(const Circuit* circuit) {
    printf("Simulating Circuit...\n");
    displayCircuit(circuit);
    
    float impedance = calculateImpedance(circuit);
    printf("Total Impedance: %.2f Ohms\n", impedance);
}

int main() {
    Circuit circuit;
    initializeCircuit(&circuit);

    addDevice(&circuit, "R1", RESISTOR, 100.0);
    addDevice(&circuit, "C1", CAPACITOR, 0.000001);
    addDevice(&circuit, "L1", INDUCTOR, 0.01);
    
    simulateCircuit(&circuit);

    return 0;
}