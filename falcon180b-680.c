//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 10
#define NUM_ELEMENTS 118

// Define structure for elements
typedef struct {
    char symbol[3];
    char name[20];
    int atomic_number;
    float atomic_mass;
} Element;

// Function to generate random index within given range
int rand_index(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print element at given index
void print_element(Element *elements, int index) {
    printf("Symbol: %s\n", elements[index].symbol);
    printf("Name: %s\n", elements[index].name);
    printf("Atomic Number: %d\n", elements[index].atomic_number);
    printf("Atomic Mass: %.2f\n\n", elements[index].atomic_mass);
}

int main() {
    srand(time(NULL));

    // Initialize elements array
    Element elements[NUM_ELEMENTS];
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        strcpy(elements[i].symbol, "???");
        strcpy(elements[i].name, "???");
        elements[i].atomic_number = 0;
        elements[i].atomic_mass = 0;
    }

    // Populate elements array with periodic table data
    elements[0].symbol[0] = 'H';
    elements[0].symbol[1] = 'g';
    elements[0].symbol[2] = '\0';
    strcpy(elements[0].name, "Hydrogen");
    elements[0].atomic_number = 1;
    elements[0].atomic_mass = 1.008;

    elements[1].symbol[0] = 'H';
    elements[1].symbol[1] = 'e';
    elements[1].symbol[2] = '\0';
    strcpy(elements[1].name, "Helium");
    elements[1].atomic_number = 2;
    elements[1].atomic_mass = 4.003;

    //... Populate remaining elements...

    // Print periodic table
    int row = 0;
    int col = 0;
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        if (col == COLS) {
            row++;
            col = 0;
        }
        printf(" %2d ", i + 1);
        print_element(elements, i);
        col++;
    }

    return 0;
}