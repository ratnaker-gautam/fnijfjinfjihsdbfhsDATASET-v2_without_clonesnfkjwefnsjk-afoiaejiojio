//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ELEMENTS 118

// Structure for each element
typedef struct {
    char name[3];
    char symbol;
    int atomic_number;
    int atomic_weight;
    char category[20];
} Element;

// Function to compare two elements based on their atomic numbers
int compare_elements(const void *a, const void *b) {
    Element *elem_a = (Element *)a;
    Element *elem_b = (Element *)b;

    if (elem_a->atomic_number < elem_b->atomic_number) {
        return -1;
    } else if (elem_a->atomic_number > elem_b->atomic_number) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the periodic table
void print_periodic_table(Element elements[], int num_elements) {
    qsort(elements, num_elements, sizeof(Element), compare_elements);

    printf("+----+----------------+--------+--------------------+\n");
    printf("| #  | Element Name     | Symbol | Atomic Number       |\n");
    printf("+----+----------------+--------+--------------------+\n");

    for (int i = 0; i < num_elements; i++) {
        printf("| %2d | %-10s | %c | %4d |\n", i+1, elements[i].name, elements[i].symbol, elements[i].atomic_number);
    }

    printf("+----+----------------+--------+--------------------+\n");
}

// Function to fill the periodic table with data
void fill_periodic_table(Element elements[], int num_elements) {
    // Hydrogen
    strcpy(elements[0].name, "Hydrogen");
    elements[0].symbol = 'H';
    elements[0].atomic_number = 1;
    strcpy(elements[0].category, "Nonmetal");

    // Helium
    strcpy(elements[1].name, "Helium");
    elements[1].symbol = 'He';
    elements[1].atomic_number = 2;
    strcpy(elements[1].category, "Noble Gas");

    //...

    // Fill the rest of the elements
}

int main() {
    Element elements[MAX_ELEMENTS];
    int num_elements = 0;

    // Fill the periodic table with data
    fill_periodic_table(elements, num_elements);

    // Print the periodic table
    print_periodic_table(elements, num_elements);

    return 0;
}