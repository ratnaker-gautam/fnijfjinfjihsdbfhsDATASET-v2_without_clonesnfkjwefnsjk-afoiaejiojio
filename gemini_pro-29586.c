//GEMINI-pro DATASET v1.0 Category: Periodic Table Quiz ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Define the periodic table data
struct Element {
    int atomic_number;
    char *name;
    char *symbol;
    float atomic_weight;
    int group;
    int period;
};

// Declare the periodic table
struct Element periodic_table[] = {
    {1, "Hydrogen", "H", 1.008, 1, 1},
    {2, "Helium", "He", 4.0026, 18, 1},
    {3, "Lithium", "Li", 6.941, 1, 2},
    {4, "Beryllium", "Be", 9.0122, 2, 2},
    {5, "Boron", "B", 10.811, 13, 2},
    {6, "Carbon", "C", 12.011, 14, 2},
    {7, "Nitrogen", "N", 14.007, 15, 2},
    {8, "Oxygen", "O", 15.999, 16, 2},
    {9, "Fluorine", "F", 18.998, 17, 2},
    {10, "Neon", "Ne", 20.180, 18, 2},
    {11, "Sodium", "Na", 22.990, 1, 3},
    {12, "Magnesium", "Mg", 24.305, 2, 3},
    {13, "Aluminum", "Al", 26.982, 13, 3},
    {14, "Silicon", "Si", 28.085, 14, 3},
    {15, "Phosphorus", "P", 30.974, 15, 3},
    {16, "Sulfur", "S", 32.066, 16, 3},
    {17, "Chlorine", "Cl", 35.453, 17, 3},
    {18, "Argon", "Ar", 39.948, 18, 3},
    {19, "Potassium", "K", 39.098, 1, 4},
    {20, "Calcium", "Ca", 40.078, 2, 4},
    {21, "Scandium", "Sc", 44.956, 3, 4},
    {22, "Titanium", "Ti", 47.867, 4, 4},
    {23, "Vanadium", "V", 50.942, 5, 4},
    {24, "Chromium", "Cr", 51.996, 6, 4},
    {25, "Manganese", "Mn", 54.938, 7, 4},
    {26, "Iron", "Fe", 55.845, 8, 4},
    {27, "Cobalt", "Co", 58.933, 9, 4},
    {28, "Nickel", "Ni", 58.693, 10, 4},
    {29, "Copper", "Cu", 63.546, 11, 4},
    {30, "Zinc", "Zn", 65.38, 12, 4},
    {31, "Gallium", "Ga", 69.723, 13, 4},
    {32, "Germanium", "Ge", 72.63, 14, 4},
    {33, "Arsenic", "As", 74.922, 15, 4},
    {34, "Selenium", "Se", 78.96, 16, 4},
    {35, "Bromine", "Br", 79.904, 17, 4},
    {36, "Krypton", "Kr", 83.798, 18, 4},
    {37, "Rubidium", "Rb", 85.468, 1, 5},
    {38, "Strontium", "Sr", 87.62, 2, 5},
    {39, "Yttrium", "Y", 88.906, 3, 5},
    {40, "Zirconium", "Zr", 91.224, 4, 5},
    // ... (remaining elements omitted for brevity)
};

// Define the number of elements in the periodic table
#define NUM_ELEMENTS (sizeof(periodic_table) / sizeof(struct Element))

// Function to print the periodic table
void print_periodic_table() {
    // Print the header
    printf("Periodic Table\n");
    printf("-----------------------------------------------------------------------------------------------------\n");
    printf("| Atomic | Name          | Symbol | Atomic Weight | Group | Period |\n");
    printf("-----------------------------------------------------------------------------------------------------\n");

    // Print the elements
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printf("| %2d     | %-12s | %-6s | %12.4f | %4d   | %4d   |\n",
            periodic_table[i].atomic_number,
            periodic_table[i].name,
            periodic_table[i].symbol,
            periodic_table[i].atomic_weight,
            periodic_table[i].group,
            periodic_table[i].period);
    }

    // Print the footer
    printf("-----------------------------------------------------------------------------------------------------\n");
}

// Function to quiz the user on the periodic table
void quiz_periodic_table() {
    // Get the user's input
    int atomic_number;
    printf("Enter the atomic number of the element you want to know about: ");
    scanf("%d", &atomic_number);

    // Find the element in the periodic table
    struct Element *element = NULL;
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        if (periodic_table[i].atomic_number == atomic_number) {
            element = &periodic_table[i];
            break;
        }
    }

    // Print the element's information
    if (element != NULL) {
        printf("The element with atomic number %d is:\n", atomic_number);
        printf("Name: %s\n", element->name);
        printf("Symbol: %s\n", element->symbol);
        printf("Atomic Weight: %f\n", element->atomic_weight);
        printf("Group: %d\n", element->group);
        printf("Period: %d\n", element->period);
    } else {
        printf("No element found with the given atomic number.\n");
    }
}

// Main function
int main() {
    // Print the periodic table
    print_periodic_table();

    // Quiz the user on the periodic table
    quiz_periodic_table();

    return 0;
}