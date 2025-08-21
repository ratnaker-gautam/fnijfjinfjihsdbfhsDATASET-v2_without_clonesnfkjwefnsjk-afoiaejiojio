//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define MAX_ELEMENTS 118

// Structure to hold element information
typedef struct {
    char symbol[3];
    char name[20];
    int atomic_number;
    float atomic_weight;
} Element;

// Function to compare two elements based on their atomic number
int compare_elements(const void *a, const void *b) {
    Element *elem1 = (Element *)a;
    Element *elem2 = (Element *)b;

    if (elem1->atomic_number < elem2->atomic_number) {
        return -1;
    } else if (elem1->atomic_number > elem2->atomic_number) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the periodic table
void print_periodic_table() {
    Element elements[MAX_ELEMENTS];

    // Initialize the elements array
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name[0] = '\0';
        elements[i].atomic_number = 0;
        elements[i].atomic_weight = 0;
    }

    // Fill in the elements array
    elements[0].symbol[0] = 'H';
    elements[0].symbol[1] = '\0';
    elements[0].name[0] = 'Hydrogen';
    elements[0].atomic_number = 1;
    elements[0].atomic_weight = 1.008;

    elements[1].symbol[0] = 'He';
    elements[1].symbol[1] = '\0';
    elements[1].name[0] = 'Helium';
    elements[1].atomic_number = 2;
    elements[1].atomic_weight = 4.003;

    //...

    // Sort the elements array
    qsort(elements, MAX_ELEMENTS, sizeof(Element), compare_elements);

    // Print the periodic table
    printf("Periodic Table:\n");
    printf("---------------------\n");
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        if (elements[i].symbol[0]!= '\0') {
            printf("%-4s %-20s %d %6.2f\n", elements[i].symbol, elements[i].name, elements[i].atomic_number, elements[i].atomic_weight);
        }
    }
}

int main() {
    print_periodic_table();

    return 0;
}