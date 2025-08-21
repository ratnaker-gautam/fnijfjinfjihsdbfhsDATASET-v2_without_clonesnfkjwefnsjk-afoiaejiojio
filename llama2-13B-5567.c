//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a struct to represent a molecule
struct molecule {
    char *name;
    int atomic_number;
    int num_atoms;
};

// Define a comparison function for sorting molecules by name
int cmp_molecule_names(const void *a, const void *b) {
    struct molecule *m1 = (struct molecule *)a;
    struct molecule *m2 = (struct molecule *)b;
    return strcmp(m1->name, m2->name);
}

// Define a function to sort an array of molecules by name
void sort_molecules_by_name(struct molecule *arr, int n) {
    qsort(arr, n, sizeof(struct molecule), cmp_molecule_names);
}

int main() {
    // Define an array of molecules
    struct molecule mol[5] = {
        {"H2O", 1, 2},
        {"CO2", 1, 3},
        {"CH4", 1, 4},
        {"N2", 1, 2},
        {"O2", 1, 2}
    };

    // Print the unsorted array
    printf("Unsorted array of molecules:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s (%d, %d)\n", mol[i].name, mol[i].atomic_number, mol[i].num_atoms);
    }

    // Sort the array by name
    sort_molecules_by_name(mol, 5);

    // Print the sorted array
    printf("Sorted array of molecules by name:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s (%d, %d)\n", mol[i].name, mol[i].atomic_number, mol[i].num_atoms);
    }

    return 0;
}