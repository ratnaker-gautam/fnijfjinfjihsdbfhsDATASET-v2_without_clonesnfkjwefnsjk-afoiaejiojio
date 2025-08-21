//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define NUM_ROUNDS 10

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    char category[20];
};

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].symbol[0] = 'A' + i;
        elements[i].symbol[1] = '\0';
        elements[i].name = 'A' + i;
        elements[i].atomic_number = i + 1;
        strcpy(elements[i].category, "Unknown");
    }
}

void shuffle_elements(struct element elements[]) {
    int i, j, temp;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        for (j = i + 1; j < NUM_ELEMENTS; j++) {
            if (rand() % 2 == 0) {
                temp = elements[i].atomic_number;
                elements[i].atomic_number = elements[j].atomic_number;
                elements[j].atomic_number = temp;
            }
        }
    }
}

int main() {
    struct element elements[NUM_ELEMENTS];
    int i, j, score = 0, round_score = 0;
    char input[10];
    srand(time(NULL));
    init_elements(elements);
    shuffle_elements(elements);
    printf("Welcome to the Periodic Table Quiz!\n");
    for (i = 0; i < NUM_ROUNDS; i++) {
        printf("Round %d:\n", i + 1);
        for (j = 0; j < NUM_ELEMENTS; j++) {
            if (elements[j].atomic_number == i + 1) {
                printf("%s (%c) - ", elements[j].symbol, elements[j].name);
                fflush(stdout);
                fgets(input, 10, stdin);
                if (strcmp(input, elements[j].symbol) == 0) {
                    printf("Correct!\n");
                    score++;
                } else {
                    printf("Incorrect. The correct answer is %s.\n", elements[j].symbol);
                }
            }
        }
        printf("Your score for this round is %d out of %d.\n", score, NUM_ELEMENTS);
        score = 0;
    }
    printf("Your final score is %d out of %d.\n", score, NUM_ELEMENTS * NUM_ROUNDS);
    return 0;
}