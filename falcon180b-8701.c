//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_ANSWERS 26

typedef struct {
    char question[100];
    char options[MAX_OPTIONS][100];
    char answer[MAX_ANSWERS];
} Question;

void generateQuestions(Question questions[]) {
    int i, j;
    for (i = 0; i < MAX_QUESTIONS; i++) {
        strcpy(questions[i].question, "Question ");
        char num[3];
        sprintf(num, "%d", i + 1);
        strcat(questions[i].question, num);
        strcat(questions[i].question, ": ");
        for (j = 0; j < MAX_OPTIONS; j++) {
            sprintf(questions[i].options[j], "Option %d: ", j + 1);
        }
        strcpy(questions[i].answer, "A");
    }
}

int main() {
    Question questions[MAX_QUESTIONS];
    generateQuestions(questions);
    int i, j, k, numCorrect = 0;
    char userAnswer[MAX_ANSWERS];

    for (i = 0; i < MAX_QUESTIONS; i++) {
        printf("%s\n", questions[i].question);
        for (j = 0; j < MAX_OPTIONS; j++) {
            printf("%s\n", questions[i].options[j]);
        }
        printf("Enter your answer: ");
        scanf("%s", userAnswer);
        if (strcmp(userAnswer, questions[i].answer) == 0) {
            numCorrect++;
        }
    }

    printf("\nYou got %d out of %d correct.\n", numCorrect, MAX_QUESTIONS);

    return 0;
}