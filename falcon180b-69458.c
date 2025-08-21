//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: ephemeral
#include <stdio.h>

#define MAX_ELEMENTS 118 // Maximum number of elements in the periodic table

// Structure to hold element information
typedef struct {
    char symbol[3]; // Element symbol (e.g. "H" for Hydrogen)
    char name[20]; // Element name (e.g. "Hydrogen")
    int atomic_number; // Atomic number of the element
    int atomic_weight; // Atomic weight of the element
} Element;

// Function to compare two elements based on their atomic numbers
int compareElements(const void* a, const void* b) {
    Element* elementA = (Element*)a;
    Element* elementB = (Element*)b;

    if (elementA->atomic_number < elementB->atomic_number) {
        return -1;
    } else if (elementA->atomic_number > elementB->atomic_number) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the periodic table
void printPeriodicTable() {
    Element elements[MAX_ELEMENTS]; // Array to hold all elements

    // Populate the elements array with element information
    elements[0].symbol[0] = 'H';
    elements[0].symbol[1] = 'g';
    elements[0].symbol[2] = '\0';
    elements[0].name[0] = 'H';
    elements[0].name[1] = 'y';
    elements[0].name[2] = 'd';
    elements[0].name[3] = 'r';
    elements[0].name[4] = 'o';
    elements[0].name[5] = 'g';
    elements[0].name[6] = 'e';
    elements[0].name[7] = 'n';
    elements[0].atomic_number = 1;
    elements[0].atomic_weight = 1.008;

    elements[1].symbol[0] = 'H';
    elements[1].symbol[1] = 'e';
    elements[1].symbol[2] = '\0';
    elements[1].name[0] = 'H';
    elements[1].name[1] = 'e';
    elements[1].name[2] = 'l';
    elements[1].name[3] = 'i';
    elements[1].name[4] = 'u';
    elements[1].name[5] ='m';
    elements[1].name[6] = '\0';
    elements[1].atomic_number = 2;
    elements[1].atomic_weight = 4.003;

    //... Populate the rest of the elements array...

    // Sort the elements array based on atomic number
    qsort(elements, MAX_ELEMENTS, sizeof(Element), compareElements);

    // Print the periodic table
    printf("+----+----------------+--------+\n");
    printf("| %3s | %20s | %10s |\n", "No.", "Element", "Atomic Weight");
    printf("+----+----------------+--------+\n");

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        if (elements[i].atomic_number == 0) {
            break;
        }

        printf("| %3d | %20s | %10d |\n", i+1, elements[i].name, elements[i].atomic_weight);
    }

    printf("+----+----------------+--------+\n");
}

int main() {
    printPeriodicTable();

    return 0;
}