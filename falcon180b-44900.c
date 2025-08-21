//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define NUM_QUESTIONS 10

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    float atomic_weight;
};

struct element elements[NUM_ELEMENTS] = {
    {"H", 'H', 1, 1.008},
    {"He", 'He', 2, 4.003},
    {"Li", 'Li', 3, 6.941},
    {"Be", 'Be', 4, 9.012},
    {"B", 'B', 5, 10.81},
    {"C", 'C', 6, 12.011},
    {"N", 'N', 7, 14.007},
    {"O", 'O', 8, 15.999},
    {"F", 'F', 9, 18.998},
    {"Ne", 'Ne', 10, 20.18}
};

int main() {
    srand(time(NULL));

    int score = 0;
    int i, j;
    char answer[3];

    for (i = 0; i < NUM_QUESTIONS; i++) {
        int index = rand() % NUM_ELEMENTS;
        struct element question = elements[index];

        printf("Question %d: What is the symbol for the element with atomic number %d? ", i + 1, question.atomic_number);

        fgets(answer, 3, stdin);
        answer[2] = '\0';

        if (strcmp(answer, question.symbol) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. The correct answer is %s.\n", question.symbol);
        }
    }

    printf("Your final score is %d out of %d.\n", score, NUM_QUESTIONS);

    return 0;
}