//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 3

struct element {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    int atomic_number;
};

int main() {
    struct element periodic_table[MAX_ELEMENTS];
    int num_elements = 0;

    // Initialize the periodic table with default values
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        strcpy(periodic_table[i].name, "Unknown");
        strcpy(periodic_table[i].symbol, "???");
        periodic_table[i].atomic_number = 0;
    }

    // Read the periodic table data from a file
    FILE *f = fopen("periodic_table.txt", "r");

    if (f == NULL) {
        printf("Error: Could not open periodic_table.txt\n");
        return 1;
    }

    char line[256];
    while (fgets(line, sizeof(line), f)!= NULL) {
        int i = 0;
        while (line[i]!= '\t') {
            i++;
        }
        line[i] = '\0';
        strcpy(periodic_table[num_elements].name, line);

        i++;
        while (line[i]!= '\t') {
            i++;
        }
        line[i] = '\0';
        strcpy(periodic_table[num_elements].symbol, line);

        i++;
        while (line[i]!= '\n') {
            i++;
        }
        line[i] = '\0';
        periodic_table[num_elements].atomic_number = atoi(line);

        num_elements++;
    }

    fclose(f);

    // Prompt the user for their name
    printf("What is your name? ");
    scanf("%s", periodic_table[num_elements - 1].name);

    // Display the periodic table
    printf("\nPeriodic Table:\n");
    for (int i = 0; i < num_elements; i++) {
        printf("%-20s %-3s %d\n", periodic_table[i].name, periodic_table[i].symbol, periodic_table[i].atomic_number);
    }

    return 0;
}