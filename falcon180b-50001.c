//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double resistance;
    double capacitance;
} component;

void calculate_voltage(component *components, int num_components, double input_voltage, double *output_voltage) {
    double total_resistance = 0;
    double total_capacitance = 0;
    int i;
    for (i = 0; i < num_components; i++) {
        total_resistance += components[i].resistance;
        total_capacitance += components[i].capacitance;
    }
    *output_voltage = input_voltage * total_resistance + total_capacitance;
}

int main() {
    component components[] = {
        {1000, 0},
        {2000, 0},
        {3000, 0},
        {4000, 0},
        {5000, 0},
        {6000, 0},
        {7000, 0},
        {8000, 0},
        {9000, 0},
        {10000, 0}
    };
    int num_components = sizeof(components) / sizeof(components[0]);
    double input_voltage = 5;
    double output_voltage;
    int i;
    printf("Circuit Resistance: ");
    for (i = 0; i < num_components; i++) {
        printf("%d ohms ", components[i].resistance);
    }
    printf("\n");
    printf("Circuit Capacitance: ");
    for (i = 0; i < num_components; i++) {
        printf("%d farads ", components[i].capacitance);
    }
    printf("\n");
    calculate_voltage(components, num_components, input_voltage, &output_voltage);
    printf("Output Voltage: %0.2f volts\n", output_voltage);
    return 0;
}