//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: safe
#include <stdio.h>
#include <stdlib.h>

// Define the periodic table
typedef struct {
    char name[30];
    char symbol[3];
    int atomic_number;
    int atomic_weight;
} Element;

// Function to print a specific element from the periodic table
void print_element(Element element) {
    printf("Name: %s\n", element.name);
    printf("Symbol: %s\n", element.symbol);
    printf("Atomic Number: %d\n", element.atomic_number);
    printf("Atomic Weight: %d\n", element.atomic_weight);
    printf("\n");
}

// Function to print the entire periodic table
void print_periodic_table() {
    Element elements[] = {
        {"Hydrogen", "H", 1, 1.008},
        {"Helium", "He", 2, 4.003},
        {"Lithium", "Li", 3, 6.941},
        {"Beryllium", "Be", 4, 9.012},
        {"Boron", "B", 5, 10.81},
        {"Carbon", "C", 6, 12.011},
        {"Nitrogen", "N", 7, 14.007},
        {"Oxygen", "O", 8, 15.999},
        {"Fluorine", "F", 9, 18.998},
        {"Neon", "Ne", 10, 20.18},
        {"Sodium", "Na", 11, 22.99},
        {"Magnesium", "Mg", 12, 24.305},
        {"Aluminum", "Al", 13, 26.982},
        {"Silicon", "Si", 14, 28.086},
        {"Phosphorus", "P", 15, 30.974},
        {"Sulfur", "S", 16, 32.066},
        {"Chlorine", "Cl", 17, 35.453},
        {"Argon", "Ar", 18, 39.948},
        {"Potassium", "K", 19, 39.102},
        {"Calcium", "Ca", 20, 40.08},
        {"Iron", "Fe", 26, 55.845},
        {"Copper", "Cu", 29, 63.55},
        {"Gold", "Au", 79, 196.97},
        {"Platinum", "Pt", 78, 195.08},
        {"Lead", "Pb", 82, 207.2}
    };

    int i;
    for (i = 0; i < sizeof(elements) / sizeof(Element); i++) {
        print_element(elements[i]);
    }
}

// Main function
int main() {
    print_periodic_table();

    return 0;
}