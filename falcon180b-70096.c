//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118 // Maximum number of elements in the periodic table

typedef struct {
    char symbol[3]; // Chemical symbol of the element
    char name[16]; // Name of the element
    int atomic_number; // Atomic number of the element
    int atomic_weight; // Atomic weight of the element
} Element;

void init_elements() {
    Element elements[MAX_ELEMENTS];
    int i = 0;

    // Initialize first two elements
    strcpy(elements[i].symbol, "H");
    strcpy(elements[i].name, "Hydrogen");
    elements[i].atomic_number = 1;
    elements[i].atomic_weight = 1.008;
    i++;

    strcpy(elements[i].symbol, "He");
    strcpy(elements[i].name, "Helium");
    elements[i].atomic_number = 2;
    elements[i].atomic_weight = 4.003;
    i++;

    // Initialize remaining elements
    for (; i < MAX_ELEMENTS; i++) {
        strcpy(elements[i].symbol, "");
        strcpy(elements[i].name, "");
        elements[i].atomic_number = 0;
        elements[i].atomic_weight = 0;
    }
}

void print_elements() {
    Element elements[MAX_ELEMENTS];
    init_elements();

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        if (elements[i].atomic_number!= 0) {
            printf("%-3s %-16s %4d %6.2f\n", elements[i].symbol, elements[i].name, elements[i].atomic_number, elements[i].atomic_weight);
        }
    }
}

int main() {
    print_elements();
    return 0;
}