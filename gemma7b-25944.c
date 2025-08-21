//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

// Define a macro to print a group of elements
#define printGroup(group) printf("Group %d: ", group);

// Define a structure to represent an element
typedef struct Element {
    char name[20];
    int atomicNumber;
    int group;
    int period;
} Element;

// Create an array of elements
Element elements[] = {
    {"Hydrogen", 1, 1, 1},
    {"Helium", 2, 1, 1},
    {"Lithium", 3, 1, 2},
    {"Sodium", 11, 1, 2},
    {"Potassium", 19, 1, 2},
    {"Fluorine", 9, 17, 2},
    {"Chlorine", 17, 17, 2},
    {"Bromine", 35, 17, 2},
    {"Iodine", 53, 17, 2}
};

int main() {
    // Print the groups of elements
    printGroup(1);
    printGroup(17);

    // Print the name of each element
    for (int i = 0; i < 9; i++) {
        printf("%s ", elements[i].name);
    }

    printf("\n");

    // Print the atomic number of each element
    for (int i = 0; i < 9; i++) {
        printf("Atomic number: %d ", elements[i].atomicNumber);
    }

    printf("\n");

    // Print the period of each element
    for (int i = 0; i < 9; i++) {
        printf("Period: %d ", elements[i].period);
    }

    return 0;
}