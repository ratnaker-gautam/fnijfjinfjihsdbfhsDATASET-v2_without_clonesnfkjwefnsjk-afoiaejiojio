//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_ANSWERS 256

typedef struct {
    char question[MAX_QUESTIONS];
    char options[MAX_OPTIONS][MAX_ANSWERS];
    char answer[MAX_ANSWERS];
    int correct_answer;
} question_t;

void generate_questions(question_t questions[]) {
    int i, j;
    for (i = 0; i < MAX_QUESTIONS; i++) {
        questions[i].correct_answer = rand() % MAX_OPTIONS;
        for (j = 0; j < MAX_OPTIONS; j++) {
            sprintf(questions[i].options[j], "Option %d", j + 1);
        }
        sprintf(questions[i].answer, "Answer %d", questions[i].correct_answer + 1);
    }
}

int main() {
    int i, j, score = 0;
    question_t questions[MAX_QUESTIONS];
    generate_questions(questions);

    printf("Welcome to the Online Examination System!\n");
    srand(time(NULL));

    for (i = 0; i < MAX_QUESTIONS; i++) {
        printf("Question %d: %s\n", i + 1, questions[i].question);
        for (j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        printf("Enter your answer: ");
        scanf("%s", questions[i].answer);

        if (strcmp(questions[i].answer, questions[i].options[questions[i].correct_answer]) == 0) {
            score++;
        }
    }

    printf("\nYour score is: %d/%d\n", score, MAX_QUESTIONS);

    return 0;
}