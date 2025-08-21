//GEMINI-pro DATASET v1.0 Category: Periodic Table Quiz ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of elements in the periodic table
#define NUM_ELEMENTS 118

// Define the structure of an element
typedef struct {
    int atomic_number;
    char *name;
    char *symbol;
    double atomic_weight;
    int group;
    int period;
} Element;

// Create an array of elements
Element elements[NUM_ELEMENTS];

// Initialize the array of elements
void initialize_elements() {
    // Element 1: Hydrogen
    elements[0].atomic_number = 1;
    elements[0].name = "Hydrogen";
    elements[0].symbol = "H";
    elements[0].atomic_weight = 1.008;
    elements[0].group = 1;
    elements[0].period = 1;

    // Element 2: Helium
    elements[1].atomic_number = 2;
    elements[1].name = "Helium";
    elements[1].symbol = "He";
    elements[1].atomic_weight = 4.0026;
    elements[1].group = 18;
    elements[1].period = 1;

    // ...

    // Element 118: Oganesson
    elements[117].atomic_number = 118;
    elements[117].name = "Oganesson";
    elements[117].symbol = "Og";
    elements[117].atomic_weight = 294;
    elements[117].group = 18;
    elements[117].period = 7;
}

// Print the periodic table
void print_periodic_table() {
    // Print the header
    printf("Atomic Number\tName\tSymbol\tAtomic Weight\tGroup\tPeriod\n");

    // Print the elements
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printf("%d\t%s\t%s\t%.3f\t%d\t%d\n",
            elements[i].atomic_number,
            elements[i].name,
            elements[i].symbol,
            elements[i].atomic_weight,
            elements[i].group,
            elements[i].period);
    }
}

// Get the element by its atomic number
Element *get_element_by_atomic_number(int atomic_number) {
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        if (elements[i].atomic_number == atomic_number) {
            return &elements[i];
        }
    }

    return NULL;
}

// Get the element by its name
Element *get_element_by_name(char *name) {
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        if (strcmp(elements[i].name, name) == 0) {
            return &elements[i];
        }
    }

    return NULL;
}

// Get the element by its symbol
Element *get_element_by_symbol(char *symbol) {
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        if (strcmp(elements[i].symbol, symbol) == 0) {
            return &elements[i];
        }
    }

    return NULL;
}

// Main function
int main() {
    // Initialize the array of elements
    initialize_elements();

    // Print the periodic table
    print_periodic_table();

    // Get the element by its atomic number
    Element *element = get_element_by_atomic_number(1);
    printf("Element with atomic number 1: %s\n", element->name);

    // Get the element by its name
    element = get_element_by_name("Helium");
    printf("Element with name Helium: %s\n", element->symbol);

    // Get the element by its symbol
    element = get_element_by_symbol("Au");
    printf("Element with symbol Au: %s\n", element->name);

    return 0;
}