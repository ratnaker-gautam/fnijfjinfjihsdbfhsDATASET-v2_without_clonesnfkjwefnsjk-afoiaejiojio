//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Define a struct to represent a molecule
struct molecule {
    char name[MAX_LENGTH];
    int atomic_number[5];
};

// Function to sort a list of molecules by their atomic number
void sort_molecules(struct molecule molecules[], int num_molecules) {
    int i, j, temp;

    // Initialize the sort indices
    for (i = 0; i < num_molecules; i++) {
        int sort_index = i;

        // Loop through the list of molecules
        for (j = i + 1; j < num_molecules; j++) {
            // Compare the current molecule with the next one
            if (strcmp(molecules[sort_index].name, molecules[j].name) > 0) {
                // If the current molecule has a higher atomic number, swap the sort indices
                temp = sort_index;
                sort_index = j;
                j = temp;
            }
        }
    }
}

int main() {
    // Define a list of molecules
    struct molecule molecules[] = {
        {"Hydrogen", {1, 1, 1, 1, 1}},
        {"Helium", {2, 2, 2, 2, 2}},
        {"Lithium", {3, 3, 3, 3, 3}},
        {"Beryllium", {4, 4, 4, 4, 4}},
        {"Boron", {5, 5, 5, 5, 5}},
        {"Carbon", {6, 6, 6, 6, 6}},
        {"Nitrogen", {7, 7, 7, 7, 7}},
        {"Oxygen", {8, 8, 8, 8, 8}},
        {"Fluorine", {9, 9, 9, 9, 9}},
        {"Neon", {10, 10, 10, 10, 10}}
    };

    // Initialize the number of molecules
    int num_molecules = sizeof(molecules) / sizeof(molecules[0]);

    // Sort the list of molecules by their atomic number
    sort_molecules(molecules, num_molecules);

    // Print the sorted list of molecules
    for (int i = 0; i < num_molecules; i++) {
        printf("%s (%d)", molecules[i].name, molecules[i].atomic_number[0]);
    }

    return 0;
}