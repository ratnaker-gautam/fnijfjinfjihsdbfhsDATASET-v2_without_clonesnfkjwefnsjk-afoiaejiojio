//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_ATTEMPTS 5
#define CORRECT_ANSWER_POINTS 10
#define INCORRECT_ANSWER_POINTS 0

typedef struct {
    char symbol[3];
    char name;
    int atomic_number;
    int atomic_weight;
} element;

void generate_quiz(element quiz_elements[NUM_ELEMENTS]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        quiz_elements[i].symbol[0] = 'A' + rand() % 26;
        quiz_elements[i].symbol[1] = 'A' + rand() % 26;
        quiz_elements[i].symbol[2] = '\0';
        quiz_elements[i].name = 'A' + rand() % 26;
        quiz_elements[i].atomic_number = rand() % 100;
        quiz_elements[i].atomic_weight = rand() % 1000;
    }
}

int main() {
    element quiz_elements[NUM_ELEMENTS];
    generate_quiz(quiz_elements);

    int score = 0;
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        int correct_answers = 0;

        for (int i = 0; i < NUM_ELEMENTS; i++) {
            printf("Question %d: What is the symbol for element %d? ", i + 1, quiz_elements[i].atomic_number);
            char input[4];
            scanf("%s", input);

            if (strcmp(input, quiz_elements[i].symbol) == 0) {
                correct_answers++;
                score += CORRECT_ANSWER_POINTS;
            } else {
                printf("Incorrect. The correct answer is %s.\n", quiz_elements[i].symbol);
            }

            attempts++;
        }

        if (correct_answers == NUM_ELEMENTS) {
            printf("Congratulations! You got all %d questions correct.\n", NUM_ELEMENTS);
            break;
        } else {
            printf("You got %d out of %d questions correct.\n", correct_answers, NUM_ELEMENTS);
        }
    }

    printf("Your final score is %d points.\n", score);

    return 0;
}