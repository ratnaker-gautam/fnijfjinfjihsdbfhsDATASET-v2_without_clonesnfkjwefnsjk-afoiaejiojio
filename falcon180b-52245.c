//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ELEMENTS 1000

typedef struct {
    double value;
    double voltage;
} element;

element circuit[MAX_ELEMENTS];

void add_element(int index, double resistance) {
    if (index >= MAX_ELEMENTS) {
        printf("Error: Circuit too large\n");
        exit(1);
    }
    circuit[index].value = resistance;
    circuit[index].voltage = 0.0;
}

void connect_elements(int index1, int index2) {
    if (index1 >= MAX_ELEMENTS || index2 >= MAX_ELEMENTS) {
        printf("Error: Invalid element index\n");
        exit(1);
    }
    circuit[index1].voltage += circuit[index2].voltage;
}

void simulate_circuit() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        if (circuit[i].value!= 0.0) {
            circuit[i].voltage = (circuit[i].value / (circuit[i].value + 1.0)) * 5.0;
        }
    }
    for (i = 0; i < MAX_ELEMENTS; i++) {
        if (circuit[i].voltage!= 0.0) {
            printf("Element %d: Voltage = %.2f\n", i, circuit[i].voltage);
        }
    }
}

int main() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        add_element(i, 0.0);
    }
    add_element(0, 10.0);
    add_element(1, 20.0);
    connect_elements(0, 1);
    simulate_circuit();
    return 0;
}