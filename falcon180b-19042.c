//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_ATTEMPTS 10

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    char category[20];
};

void initialize_elements(struct element elements[]) {
    int i;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].symbol[1] = '\0';
        elements[i].symbol[2] = '\0';
        elements[i].name = '\0';
        elements[i].atomic_number = 0;
        elements[i].category[0] = '\0';
    }
}

void populate_elements(struct element elements[]) {
    int i;
    char filename[50];
    FILE *file;

    for (i = 0; i < NUM_ELEMENTS; i++) {
        sprintf(filename, "element_%d.txt", i+1);
        file = fopen(filename, "r");

        if (file!= NULL) {
            fscanf(file, "%s %c %d %s", elements[i].symbol, &elements[i].name, &elements[i].atomic_number, elements[i].category);
            fclose(file);
        } else {
            printf("Error reading file for element %d\n", i+1);
            exit(1);
        }
    }
}

int main() {
    srand(time(0));
    struct element elements[NUM_ELEMENTS];
    int score = 0;
    int attempts = 0;
    int i;

    initialize_elements(elements);
    populate_elements(elements);

    while (attempts < MAX_ATTEMPTS && score < NUM_ELEMENTS) {
        int index = rand() % NUM_ELEMENTS;
        printf("Guess the symbol for element %d:\n", index+1);

        char guess[3];
        scanf("%s", guess);

        if (strcmp(guess, elements[index].symbol) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. The correct symbol is %s.\n", elements[index].symbol);
        }

        attempts++;
    }

    printf("Your final score is %d out of %d.\n", score, NUM_ELEMENTS);

    return 0;
}