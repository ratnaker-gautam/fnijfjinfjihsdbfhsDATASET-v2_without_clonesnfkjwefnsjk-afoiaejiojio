//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define MAX_QUESTIONS 10
#define MAX_ANSWER_LEN 3

struct element {
    char symbol[MAX_ANSWER_LEN];
    char name[MAX_ANSWER_LEN];
    int atomic_number;
};

struct question {
    char element[MAX_ANSWER_LEN];
    int correct_answer;
};

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name[0] = '\0';
        elements[i].atomic_number = 0;
    }
}

void init_questions(struct question questions[]) {
    int i;
    for (i = 0; i < MAX_QUESTIONS; i++) {
        questions[i].element[0] = '\0';
        questions[i].correct_answer = 0;
    }
}

void generate_questions(struct element elements[], struct question questions[]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_QUESTIONS; i++) {
        do {
            j = rand() % MAX_ELEMENTS;
        } while (questions[i].correct_answer == j);
        strcpy(questions[i].element, elements[j].symbol);
        questions[i].correct_answer = j;
    }
}

int main() {
    struct element elements[MAX_ELEMENTS];
    init_elements(elements);
    struct question questions[MAX_QUESTIONS];
    init_questions(questions);
    generate_questions(elements, questions);

    int num_correct = 0;
    int total_questions = 0;

    printf("Welcome to the C Periodic Table Quiz!\n");

    while (total_questions < MAX_QUESTIONS) {
        int user_answer;
        printf("Question %d: What is the symbol for element #%d? ", total_questions + 1, questions[total_questions].correct_answer);
        scanf("%d", &user_answer);
        total_questions++;

        if (user_answer == questions[total_questions - 1].correct_answer) {
            num_correct++;
        }
    }

    printf("You answered %d out of %d questions correctly.\n", num_correct, MAX_QUESTIONS);

    return 0;
}