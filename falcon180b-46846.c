//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Define the elements and their properties
#define NUM_ELEMENTS 118

struct element {
    char name[3];
    char symbol[3];
    int atomic_number;
    int group;
    int period;
    char category[20];
};

void print_element(struct element element) {
    printf("Name: %s\n", element.name);
    printf("Symbol: %s\n", element.symbol);
    printf("Atomic number: %d\n", element.atomic_number);
    printf("Group: %d\n", element.group);
    printf("Period: %d\n", element.period);
    printf("Category: %s\n\n", element.category);
}

int main() {
    struct element elements[NUM_ELEMENTS];

    // Initialize the elements array
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].name[0] = '\0';
        elements[i].symbol[0] = '\0';
        elements[i].atomic_number = 0;
        elements[i].group = 0;
        elements[i].period = 0;
        elements[i].category[0] = '\0';
    }

    // Fill in the elements array with data
    elements[0].name[0] = 'H';
    elements[0].symbol[0] = 'H';
    elements[0].atomic_number = 1;
    elements[0].group = 1;
    elements[0].period = 1;
    strcpy(elements[0].category, "Nonmetal");

    elements[1].name[0] = 'He';
    elements[1].symbol[0] = 'He';
    elements[1].atomic_number = 2;
    elements[1].group = 18;
    elements[1].period = 1;
    strcpy(elements[1].category, "Noble gas");

    //... fill in the rest of the elements array...

    // Print out the periodic table
    printf("Periodic Table of Elements\n");
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        if (elements[i].name[0]!= '\0') {
            print_element(elements[i]);
        }
    }

    return 0;
}