//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_OPTIONS 4
#define BUFFER_SIZE 100

typedef struct {
    char question[BUFFER_SIZE];
    char options[MAX_OPTIONS][BUFFER_SIZE];
    int correct_answer;
} Question;

void initializeQuestions(Question *questions) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Rome");
    questions[0].correct_answer = 2;

    strcpy(questions[1].question, "Who wrote 'Hamlet'?");
    strcpy(questions[1].options[0], "Charles Dickens");
    strcpy(questions[1].options[1], "William Shakespeare");
    strcpy(questions[1].options[2], "Mark Twain");
    strcpy(questions[1].options[3], "Jane Austen");
    questions[1].correct_answer = 1;

    strcpy(questions[2].question, "What is the largest planet in our Solar System?");
    strcpy(questions[2].options[0], "Earth");
    strcpy(questions[2].options[1], "Mars");
    strcpy(questions[2].options[2], "Jupiter");
    strcpy(questions[2].options[3], "Saturn");
    questions[2].correct_answer = 2;

    strcpy(questions[3].question, "What is the chemical symbol for gold?");
    strcpy(questions[3].options[0], "Au");
    strcpy(questions[3].options[1], "Ag");
    strcpy(questions[3].options[2], "Pb");
    strcpy(questions[3].options[3], "Fe");
    questions[3].correct_answer = 0;

    strcpy(questions[4].question, "Which element is essential for respiration?");
    strcpy(questions[4].options[0], "Oxygen");
    strcpy(questions[4].options[1], "Hydrogen");
    strcpy(questions[4].options[2], "Carbon Dioxide");
    strcpy(questions[4].options[3], "Nitrogen");
    questions[4].correct_answer = 0;
}

void conductExamination(Question *questions) {
    int score = 0;
    int answer;
    char name[BUFFER_SIZE];

    printf("Welcome to the Online Examination System!\n");
    printf("Enter your name: ");
    fgets(name, BUFFER_SIZE, stdin);
    name[strcspn(name, "\n")] = 0; // Remove trailing newline

    printf("\nHello, %s! Let's begin the exam.\n", name);
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("  %d. %s\n", j + 1, questions[i].options[j]);
        }
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &answer);

        if(answer - 1 == questions[i].correct_answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect! The right answer is %s.\n", questions[i].options[questions[i].correct_answer]);
        }
    }

    printf("\nExam completed! Your score: %d out of %d\n", score, MAX_QUESTIONS);
}

int main() {
    Question questions[MAX_QUESTIONS];
    initializeQuestions(questions);
    conductExamination(questions);
    return 0;
}