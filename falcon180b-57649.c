//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 50
#define MAX_SYMBOL_LENGTH 3

struct element {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    int atomic_number;
    int atomic_weight;
};

void print_element(struct element *element) {
    printf("Name: %s\nSymbol: %s\nAtomic Number: %d\nAtomic Weight: %d\n", element->name, element->symbol, element->atomic_number, element->atomic_weight);
}

int main() {
    struct element elements[MAX_ELEMENTS];
    int num_elements = 0;

    // Initialize the elements array with the first 118 elements
    for(int i = 0; i < MAX_ELEMENTS; i++) {
        strcpy(elements[i].name, "");
        strcpy(elements[i].symbol, "");
        elements[i].atomic_number = 0;
        elements[i].atomic_weight = 0;
    }

    // Read in the periodic table data from a file
    FILE *file = fopen("periodic_table.txt", "r");
    if(file == NULL) {
        printf("Error: could not open periodic_table.txt\n");
        exit(1);
    }

    char line[100];
    while(fgets(line, sizeof(line), file)!= NULL) {
        int atomic_number = 0;
        int atomic_weight = 0;
        int name_length = 0;
        int symbol_length = 0;

        // Parse the line into the element's properties
        sscanf(line, "%s %d %d %s %s", elements[num_elements].name, &atomic_number, &atomic_weight, elements[num_elements].symbol, elements[num_elements].name + name_length);
        elements[num_elements].atomic_number = atomic_number;
        elements[num_elements].atomic_weight = atomic_weight;
        elements[num_elements].name[name_length] = '\0';
        elements[num_elements].symbol[symbol_length] = '\0';

        num_elements++;
    }

    fclose(file);

    // Print the periodic table
    printf("Periodic Table:\n");
    for(int i = 0; i < num_elements; i++) {
        if(strlen(elements[i].name) > 0 && strlen(elements[i].symbol) > 0) {
            print_element(&elements[i]);
        }
    }

    return 0;
}