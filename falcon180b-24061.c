//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double value;
    int type; // 0 for voltage, 1 for current
} component;

void add_component(component *components, int num_components, double value, int type) {
    components[num_components].value = value;
    components[num_components].type = type;
    num_components++;
}

double calculate_voltage(component *components, int num_components, int index) {
    double voltage = 0;
    for (int i = 0; i < num_components; i++) {
        if (components[i].type == 0) {
            voltage += components[i].value;
        } else if (components[i].type == 1) {
            if (i == index) {
                voltage -= components[i].value;
            } else {
                voltage += components[i].value;
            }
        }
    }
    return voltage;
}

double calculate_current(component *components, int num_components, int index) {
    double current = 0;
    for (int i = 0; i < num_components; i++) {
        if (components[i].type == 0) {
            if (i == index) {
                current += components[i].value;
            } else {
                current -= components[i].value;
            }
        } else if (components[i].type == 1) {
            if (i == index) {
                current -= components[i].value;
            } else {
                current += components[i].value;
            }
        }
    }
    return current;
}

int main() {
    // Example circuit:
    // V1 -> R1 -> R2 -> V2
    // 10V 1kOhm 1kOhm 0V
    component components[] = {
        {10, 0},
        {1000, 0},
        {1000, 0},
        {0, 0}
    };
    int num_components = 4;

    double v1 = calculate_voltage(components, num_components, 0);
    double i1 = calculate_current(components, num_components, 0);
    double v2 = calculate_voltage(components, num_components, 3);
    double i2 = calculate_current(components, num_components, 3);

    printf("V1 = %gV, I1 = %gA\n", v1, i1);
    printf("V2 = %gV, I2 = %gA\n", v2, i2);

    return 0;
}