//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118

// Structure to hold element information
typedef struct {
    char* name;
    char* symbol;
    int atomic_number;
    char* category;
} Element;

// Function prototypes
void generateElements(Element elements[]);
void printElement(Element element);
int compareElements(const void* a, const void* b);

// Main function
int main() {
    srand(time(NULL));

    Element elements[NUM_ELEMENTS];
    generateElements(elements);

    // Sort the elements by name
    qsort(elements, NUM_ELEMENTS, sizeof(Element), compareElements);

    // Print the periodic table
    printf("Periodic Table:\n");
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printElement(elements[i]);
    }

    return 0;
}

// Generate random elements
void generateElements(Element elements[]) {
    const char* categories[] = {"Alkali Metals", "Alkaline Earth Metals", "Transition Metals",
                                "Post-Transition Metals", "Metalloids", "Nonmetals", "Halogens",
                                "Noble Gases"};

    for (int i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].name = malloc(16 * sizeof(char));
        elements[i].symbol = malloc(3 * sizeof(char));
        elements[i].atomic_number = rand() % 118 + 1;
        elements[i].category = categories[rand() % 8];

        sprintf(elements[i].name, "Element %d", elements[i].atomic_number);
        sprintf(elements[i].symbol, "%c%d", 'A' + (elements[i].atomic_number - 1) % 26,
                elements[i].atomic_number / 26 + 1);
    }
}

// Print an element
void printElement(Element element) {
    printf("%-16s %-3s %s\n", element.name, element.symbol, element.category);
}

// Compare function for qsort
int compareElements(const void* a, const void* b) {
    return strcmp(((Element*)a)->name, ((Element*)b)->name);
}