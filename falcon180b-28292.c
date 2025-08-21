//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118 // Maximum number of elements in the periodic table
#define MAX_NAME_LENGTH 100 // Maximum length of an element name
#define MAX_SYMBOL_LENGTH 3 // Maximum length of an element symbol

// Structure to represent an element in the periodic table
typedef struct {
    char name[MAX_NAME_LENGTH]; // Element name
    char symbol[MAX_SYMBOL_LENGTH]; // Element symbol
    int atomicNumber; // Atomic number
} Element;

// Function to compare two elements based on their atomic number
int compareElements(const void* a, const void* b) {
    Element* elementA = (Element*)a;
    Element* elementB = (Element*)b;

    if (elementA->atomicNumber < elementB->atomicNumber) {
        return -1;
    } else if (elementA->atomicNumber > elementB->atomicNumber) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the periodic table
void printPeriodicTable() {
    Element elements[MAX_ELEMENTS];

    // Initialize the elements array with default values
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        strcpy(elements[i].name, "");
        strcpy(elements[i].symbol, "");
        elements[i].atomicNumber = 0;
    }

    // Fill the elements array with data from a text file
    FILE* file = fopen("periodic_table.txt", "r");
    if (file == NULL) {
        printf("Error: could not open periodic_table.txt\n");
        exit(1);
    }

    char line[256];
    int lineNumber = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        lineNumber++;

        // Split the line into name, symbol, and atomic number
        char* name = strtok(line, ",");
        char* symbol = strtok(NULL, ",");
        int atomicNumber = atoi(strtok(NULL, ","));

        // Store the data in the elements array
        strcpy(elements[atomicNumber].name, name);
        strcpy(elements[atomicNumber].symbol, symbol);
        elements[atomicNumber].atomicNumber = atomicNumber;
    }

    fclose(file);

    // Sort the elements array by atomic number
    qsort(elements, MAX_ELEMENTS, sizeof(Element), compareElements);

    // Print the periodic table
    printf("Periodic Table:\n");
    for (int i = 1; i <= MAX_ELEMENTS; i++) {
        if (elements[i-1].name[0]!= '\0') {
            printf("%d. %s (%s) - Atomic number: %d\n", i, elements[i-1].name, elements[i-1].symbol, elements[i-1].atomicNumber);
        }
    }
}

int main() {
    printPeriodicTable();

    return 0;
}