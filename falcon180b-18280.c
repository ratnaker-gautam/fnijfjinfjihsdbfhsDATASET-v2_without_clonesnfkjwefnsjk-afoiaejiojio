//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_ELEMENTS 118

typedef struct {
    char name[3];
    char symbol;
    int atomic_number;
    int atomic_weight;
} Element;

// Function to compare two elements based on their atomic numbers
int compare_elements(const void *a, const void *b) {
    Element *element1 = (Element *)a;
    Element *element2 = (Element *)b;

    if (element1->atomic_number < element2->atomic_number) {
        return -1;
    } else if (element1->atomic_number > element2->atomic_number) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the periodic table
void print_periodic_table() {
    Element elements[MAX_ELEMENTS];

    // Initialize the elements array with default values
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].name[0] = '\0';
        elements[i].symbol = '\0';
        elements[i].atomic_number = 0;
        elements[i].atomic_weight = 0;
    }

    // Fill the elements array with actual data
    elements[0].name[0] = 'H';
    elements[0].name[1] = 'y';
    elements[0].name[2] = 'd';
    elements[0].symbol = 'H';
    elements[0].atomic_number = 1;
    elements[0].atomic_weight = 1.008;

    elements[1].name[0] = 'H';
    elements[1].name[1] = 'e';
    elements[1].name[2] = 'l';
    elements[1].symbol = 'He';
    elements[1].atomic_number = 2;
    elements[1].atomic_weight = 4.003;

    //...

    // Sort the elements array based on their atomic numbers
    qsort(elements, MAX_ELEMENTS, sizeof(Element), compare_elements);

    // Print the periodic table
    printf("Periodic Table:\n");
    printf("+-----------------+\n");
    printf("|  Element  | Symbol | Atomic Number | Atomic Weight |\n");
    printf("+-----------------+\n");

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        if (elements[i].name[0]!= '\0') {
            printf("| %10s | %2c | %6d | %6d |\n", elements[i].name, elements[i].symbol, elements[i].atomic_number, elements[i].atomic_weight);
        }
    }

    printf("+-----------------+\n");
}

int main() {
    print_periodic_table();

    return 0;
}