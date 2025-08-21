//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118 // Maximum number of elements in the periodic table

struct Element {
    char symbol[3]; // Chemical symbol (e.g., H for Hydrogen)
    char name[20]; // Element name (e.g., Hydrogen)
    int atomic_number; // Atomic number
    int atomic_weight; // Atomic weight
};

void generate_periodic_table(struct Element elements[]) {
    // Populate the periodic table with random elements
    srand(time(NULL)); // Seed the random number generator with the current time

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = 'A' + rand() % 26; // Generate a random chemical symbol
        elements[i].symbol[1] = 'A' + rand() % 26;
        elements[i].symbol[2] = '\0';

        elements[i].name[0] = 'A' + rand() % 26; // Generate a random element name
        elements[i].name[1] = 'a' + rand() % 26;
        elements[i].name[2] = '\0';

        elements[i].atomic_number = rand() % 1000; // Generate a random atomic number
        elements[i].atomic_weight = rand() % 1000;
    }
}

int main() {
    struct Element elements[MAX_ELEMENTS];
    generate_periodic_table(elements);

    int num_elements = 0;
    int num_correct = 0;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("How many elements would you like to quiz? ");
    scanf("%d", &num_elements);

    for (int i = 0; i < num_elements; i++) {
        int index = rand() % MAX_ELEMENTS;
        struct Element element = elements[index];

        printf("\nElement %d:\n", i + 1);
        printf("Symbol: %s\n", element.symbol);
        printf("Name: %s\n", element.name);
        printf("Atomic Number: %d\n", element.atomic_number);
        printf("Atomic Weight: %d\n", element.atomic_weight);

        char answer[20];
        printf("Enter the name of the element: ");
        scanf("%s", answer);

        if (strcmp(answer, element.name) == 0) {
            num_correct++;
        }
    }

    printf("\nYou got %d out of %d correct!\n", num_correct, num_elements);

    return 0;
}