//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: cheerful
#include <stdio.h>

#define MAX_COMPONENTS 10

typedef struct {
    char name[20];
    float resistance; // in ohms
} Resistor;

typedef struct {
    float voltage; // in volts
} VoltageSource;

typedef struct {
    Resistor resistors[MAX_COMPONENTS];
    VoltageSource voltageSource;
    int resistorCount;
} Circuit;

// Function prototypes
void addResistor(Circuit *circuit, const char *name, float resistance);
void setVoltageSource(Circuit *circuit, float voltage);
float calculateCurrent(const Circuit *circuit);
void displayCircuit(const Circuit *circuit);

int main() {
    Circuit myCircuit = { .resistorCount = 0, .voltageSource = {0} };
    
    printf("🎉 Welcome to the Circuit Simulator! 🎉\n");
    
    setVoltageSource(&myCircuit, 12.0); // Set voltage to 12 volts!
    printf("🔌 Voltage Source set to: %.2f V\n", myCircuit.voltageSource.voltage);
    
    addResistor(&myCircuit, "R1", 4.0);
    addResistor(&myCircuit, "R2", 8.0);
    
    displayCircuit(&myCircuit);

    float current = calculateCurrent(&myCircuit);
    printf("🌈 Current flowing through the circuit: %.2f A\n", current);
    
    printf("✨ Thank you for using the Circuit Simulator! 🌟\n");
    return 0;
}

void addResistor(Circuit *circuit, const char *name, float resistance) {
    if (circuit->resistorCount < MAX_COMPONENTS) {
        snprintf(circuit->resistors[circuit->resistorCount].name, 20, "%s", name);
        circuit->resistors[circuit->resistorCount].resistance = resistance;
        circuit->resistorCount++;
        printf("🎉 Resistor %s with resistance %.2f Ω added successfully!\n", name, resistance);
    } else {
        printf("⚠️ Oh no! Cannot add more resistors, maximum limit reached!\n");
    }
}

void setVoltageSource(Circuit *circuit, float voltage) {
    circuit->voltageSource.voltage = voltage;
}

float calculateCurrent(const Circuit *circuit) {
    float totalResistance = 0.0;
    for (int i = 0; i < circuit->resistorCount; i++) {
        totalResistance += circuit->resistors[i].resistance;
    }
    if (totalResistance == 0) {
        printf("⚠️ Total resistance cannot be zero!\n");
        return 0;
    }
    return circuit->voltageSource.voltage / totalResistance;
}

void displayCircuit(const Circuit *circuit) {
    printf("📊 Current Circuit Components:\n");
    for (int i = 0; i < circuit->resistorCount; i++) {
        printf("  - Resistor %s: %.2f Ω\n", circuit->resistors[i].name, circuit->resistors[i].resistance);
    }
}