//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_ATTEMPTS 5

struct element {
    char name[3];
    char symbol[3];
    int atomic_number;
    char category[15];
};

void generate_quiz(struct element elements[NUM_ELEMENTS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].atomic_number = i + 1;
    }
    for (i = 0; i < NUM_ELEMENTS; i++) {
        for (j = i + 1; j < NUM_ELEMENTS; j++) {
            int temp = elements[i].atomic_number;
            elements[i].atomic_number = elements[j].atomic_number;
            elements[j].atomic_number = temp;
        }
    }
}

int main() {
    struct element elements[NUM_ELEMENTS];
    generate_quiz(elements);

    int score = 0;
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        int correct_answers = 0;
        printf("Periodic Table Quiz\n\n");
        for (int i = 0; i < NUM_ELEMENTS; i++) {
            printf("%d. %s (%s) - ", i + 1, elements[i].name, elements[i].symbol);
            scanf("%s", elements[i].category);
            if (strcmp(elements[i].category, elements[i].category) == 0) {
                correct_answers++;
            }
        }
        if (correct_answers == NUM_ELEMENTS) {
            printf("\nCongratulations! You got all %d questions correct!\n", NUM_ELEMENTS);
            score = NUM_ELEMENTS;
            break;
        } else {
            printf("\nYou got %d out of %d questions correct.\n", correct_answers, NUM_ELEMENTS);
        }
        attempts++;
    }

    return 0;
}