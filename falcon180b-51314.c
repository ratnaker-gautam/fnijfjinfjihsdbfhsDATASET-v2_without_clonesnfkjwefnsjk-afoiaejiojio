//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118 // Maximum number of elements in the periodic table

struct element {
    char symbol[3]; // Chemical symbol of the element
    char name[20]; // Name of the element
};

void generate_table(struct element table[MAX_ELEMENTS]) {
    // Function to generate the periodic table
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        table[i].symbol[0] = 'A' + i; // Set the chemical symbol based on the position in the table
        table[i].name[0] = '\0'; // Initialize the name to an empty string
    }
}

void populate_table(struct element table[MAX_ELEMENTS]) {
    // Function to populate the periodic table with element names
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        if (table[i].name[0] == '\0') { // Check if the name is empty
            printf("Enter the name for element %s: ", table[i].symbol);
            scanf("%s", table[i].name);
        }
    }
}

void print_table(struct element table[MAX_ELEMENTS]) {
    // Function to print the periodic table
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        printf("%-3s %-20s\n", table[i].symbol, table[i].name);
    }
}

int main() {
    struct element table[MAX_ELEMENTS]; // Declare the periodic table array

    srand(time(NULL)); // Seed the random number generator with the current time

    generate_table(table); // Generate the periodic table
    populate_table(table); // Populate the periodic table with element names

    print_table(table); // Print the periodic table

    return 0;
}