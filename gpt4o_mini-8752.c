//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: scientific
#include <stdio.h>
#include <string.h>

#define MAX_ELEMENTS 118

typedef struct {
    char symbol[3]; // Maximum 2 letters + null terminator
    char name[20];
    int atomicNumber;
    float atomicWeight;
} Element;

void initializePeriodTable(Element periodicTable[]) {
    // Initialize the first 10 elements of the periodic table (as an example)
    strcpy(periodicTable[0].symbol, "H");
    strcpy(periodicTable[0].name, "Hydrogen");
    periodicTable[0].atomicNumber = 1;
    periodicTable[0].atomicWeight = 1.008f;

    strcpy(periodicTable[1].symbol, "He");
    strcpy(periodicTable[1].name, "Helium");
    periodicTable[1].atomicNumber = 2;
    periodicTable[1].atomicWeight = 4.0026f;

    strcpy(periodicTable[2].symbol, "Li");
    strcpy(periodicTable[2].name, "Lithium");
    periodicTable[2].atomicNumber = 3;
    periodicTable[2].atomicWeight = 6.94f;

    strcpy(periodicTable[3].symbol, "Be");
    strcpy(periodicTable[3].name, "Beryllium");
    periodicTable[3].atomicNumber = 4;
    periodicTable[3].atomicWeight = 9.0122f;

    strcpy(periodicTable[4].symbol, "B");
    strcpy(periodicTable[4].name, "Boron");
    periodicTable[4].atomicNumber = 5;
    periodicTable[4].atomicWeight = 10.81f;

    strcpy(periodicTable[5].symbol, "C");
    strcpy(periodicTable[5].name, "Carbon");
    periodicTable[5].atomicNumber = 6;
    periodicTable[5].atomicWeight = 12.011f;

    strcpy(periodicTable[6].symbol, "N");
    strcpy(periodicTable[6].name, "Nitrogen");
    periodicTable[6].atomicNumber = 7;
    periodicTable[6].atomicWeight = 14.007f;

    strcpy(periodicTable[7].symbol, "O");
    strcpy(periodicTable[7].name, "Oxygen");
    periodicTable[7].atomicNumber = 8;
    periodicTable[7].atomicWeight = 15.999f;

    strcpy(periodicTable[8].symbol, "F");
    strcpy(periodicTable[8].name, "Fluorine");
    periodicTable[8].atomicNumber = 9;
    periodicTable[8].atomicWeight = 18.998f;

    strcpy(periodicTable[9].symbol, "Ne");
    strcpy(periodicTable[9].name, "Neon");
    periodicTable[9].atomicNumber = 10;
    periodicTable[9].atomicWeight = 20.180f;
}

void displayElement(const Element *element) {
    printf("Atomic Number: %d\n", element->atomicNumber);
    printf("Element Name: %s\n", element->name);
    printf("Symbol: %s\n", element->symbol);
    printf("Atomic Weight: %.4f\n", element->atomicWeight);
}

void searchElementBySymbol(const Element periodicTable[], const char *symbol) {
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        if (strcmp(periodicTable[i].symbol, symbol) == 0) {
            displayElement(&periodicTable[i]);
            return;
        }
    }
    printf("Element with symbol '%s' not found.\n", symbol);
}

void searchElementByName(const Element periodicTable[], const char *name) {
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        if (strcasecmp(periodicTable[i].name, name) == 0) {
            displayElement(&periodicTable[i]);
            return;
        }
    }
    printf("Element with name '%s' not found.\n", name);
}

int main() {
    Element periodicTable[MAX_ELEMENTS];
    initializePeriodTable(periodicTable);

    int choice;
    char input[20];

    do {
        printf("\n** Periodic Table Quiz **\n");
        printf("1. Search Element by Symbol\n");
        printf("2. Search Element by Name\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Element Symbol: ");
                scanf("%s", input);
                searchElementBySymbol(periodicTable, input);
                break;
            case 2:
                printf("Enter Element Name: ");
                scanf("%s", input);
                searchElementByName(periodicTable, input);
                break;
            case 3:
                printf("Exiting the quiz.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}