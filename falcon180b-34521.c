//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ELEMENTS 1000

typedef struct {
    double value;
    int connected[MAX_ELEMENTS];
    int num_connected;
    double voltage;
} Element;

Element elements[MAX_ELEMENTS];
int num_elements;

void init() {
    num_elements = 0;
}

void add_element(double value) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: Maximum number of elements reached.\n");
        exit(1);
    }
    elements[num_elements].value = value;
    elements[num_elements].num_connected = 0;
    elements[num_elements].voltage = 0;
    num_elements++;
}

void connect_elements(int element1, int element2) {
    if (element1 < 0 || element1 >= num_elements || element2 < 0 || element2 >= num_elements) {
        printf("Error: Invalid element index.\n");
        exit(1);
    }
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        if (elements[element1].connected[i] == -1 && elements[element2].connected[i] == -1) {
            elements[element1].connected[i] = element2;
            elements[element2].connected[i] = element1;
            elements[element1].num_connected++;
            elements[element2].num_connected++;
            break;
        }
    }
}

void simulate() {
    int i, j;
    for (i = 0; i < num_elements; i++) {
        elements[i].voltage = 0;
        for (j = 0; j < MAX_ELEMENTS; j++) {
            if (elements[i].connected[j]!= -1) {
                elements[i].voltage += elements[elements[i].connected[j]].voltage;
            }
        }
        printf("Element %d voltage: %.2f\n", i, elements[i].voltage);
    }
}

int main() {
    init();
    add_element(1.5);
    add_element(2.7);
    add_element(3.2);
    connect_elements(0, 1);
    connect_elements(1, 2);
    simulate();
    return 0;
}