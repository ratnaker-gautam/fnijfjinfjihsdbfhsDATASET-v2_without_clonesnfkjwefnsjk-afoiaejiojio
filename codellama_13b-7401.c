//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4

typedef struct {
    char question[100];
    char options[MAX_ANSWERS][100];
    char correct_answer[100];
} question;

question questions[MAX_QUESTIONS];

void generate_questions() {
    srand(time(NULL));
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        strcpy(questions[i].question, "What is the capital of France?");
        strcpy(questions[i].options[0], "Paris");
        strcpy(questions[i].options[1], "London");
        strcpy(questions[i].options[2], "Rome");
        strcpy(questions[i].options[3], "Berlin");
        strcpy(questions[i].correct_answer, "Paris");
    }
}

void shuffle_questions() {
    int i, j, k;
    question temp;
    for (i = 0; i < MAX_QUESTIONS; i++) {
        j = rand() % MAX_QUESTIONS;
        k = rand() % MAX_QUESTIONS;
        temp = questions[j];
        questions[j] = questions[k];
        questions[k] = temp;
    }
}

void print_questions() {
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%s\n", questions[i].question);
        for (int j = 0; j < MAX_ANSWERS; j++) {
            printf("%s\n", questions[i].options[j]);
        }
        printf("\n");
    }
}

int main() {
    generate_questions();
    shuffle_questions();
    print_questions();
    return 0;
}