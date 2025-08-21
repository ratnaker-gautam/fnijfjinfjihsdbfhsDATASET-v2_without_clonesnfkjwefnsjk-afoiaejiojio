//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_ANSWERS 26

typedef struct {
    char question[100];
    char options[MAX_OPTIONS][100];
    char answer[MAX_ANSWERS];
} question_t;

void read_questions(question_t questions[]) {
    FILE *fp;
    char line[100];
    int i, j;

    fp = fopen("questions.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    i = 0;

    while (fgets(line, 100, fp)!= NULL) {
        strcpy(questions[i].question, line);

        j = 0;

        while (fgets(line, 100, fp)!= NULL && j < MAX_OPTIONS) {
            strcpy(questions[i].options[j], line);
            j++;
        }

        questions[i].answer[0] = tolower(line[0]);
        strcat(questions[i].answer, &line[1]);

        i++;
    }

    fclose(fp);
}

int main() {
    question_t questions[MAX_QUESTIONS];
    int num_questions, i, j, score;
    char answer[MAX_ANSWERS];

    read_questions(questions);

    printf("Welcome to the Online Examination System.\n");
    printf("Please enter your name: ");
    scanf("%s", questions[0].answer);

    num_questions = 0;

    for (i = 1; i < MAX_QUESTIONS; i++) {
        if (questions[i].question[0]!= '\0') {
            num_questions++;
        }
    }

    printf("You will be asked %d questions.\n", num_questions);

    for (i = 1; i < MAX_QUESTIONS; i++) {
        if (questions[i].question[0]!= '\0') {
            printf("\n%s\n", questions[i].question);

            for (j = 0; j < MAX_OPTIONS; j++) {
                printf("%c. %s\n", 'A' + j, questions[i].options[j]);
            }

            printf("Enter your answer (A, B, C or D): ");
            scanf(" %s", answer);

            if (strcmp(answer, questions[i].answer) == 0) {
                printf("Correct!\n");
                score++;
            } else {
                printf("Incorrect. The correct answer is %s.\n", questions[i].answer);
            }
        }
    }

    printf("\nYour final score is %d out of %d.\n", score, num_questions);

    return 0;
}