//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

int main() {
    int num_elements, i;
    char *elements[118]; // 118 known elements as of 2021
    char *symbols[118]; // 118 known elements as of 2021
    int *atomic_numbers[118]; // 118 known elements as of 2021
    int *atomic_masses[118]; // 118 known elements as of 2021

    // Initialize the arrays
    for (i = 0; i < 118; ++i) {
        elements[i] = (char*)malloc(10 * sizeof(char));
        symbols[i] = (char*)malloc(3 * sizeof(char));
        atomic_numbers[i] = (int*)malloc(sizeof(int));
        atomic_masses[i] = (int*)malloc(sizeof(int));
    }

    // Populate the arrays
    elements[0] = "Hydrogen";
    symbols[0] = "H";
    *atomic_numbers[0] = 1;
    *atomic_masses[0] = 1;

    elements[1] = "Helium";
    symbols[1] = "He";
    *atomic_numbers[1] = 2;
    *atomic_masses[1] = 4;

    //...

    num_elements = 118;

    // Quiz the user
    int num_correct = 0;
    int num_incorrect = 0;

    for (i = 0; i < num_elements; ++i) {
        printf("Element %d: ", i + 1);
        printf("Symbol: %s\n", symbols[i]);
        printf("Atomic Number: %d\n", *atomic_numbers[i]);
        printf("Atomic Mass: %d\n\n", *atomic_masses[i]);

        char input[10];
        scanf("%s", input);

        if (strcmp(input, symbols[i]) == 0) {
            ++num_correct;
        } else {
            ++num_incorrect;
        }
    }

    printf("You got %d correct and %d incorrect.\n", num_correct, num_incorrect);

    return 0;
}