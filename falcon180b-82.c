//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_ANSWER_LENGTH 50
#define PASS_MARK 50

typedef struct {
    char question[100];
    char options[MAX_OPTIONS][MAX_ANSWER_LENGTH];
    char answer[MAX_ANSWER_LENGTH];
    int correct_answer;
} Question;

void read_questions(Question questions[]) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("questions.txt", "r");

    if (fp == NULL) {
        printf("Error: Unable to open questions file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        strcpy(questions[i].question, line);

        int j = 0;
        char option[MAX_ANSWER_LENGTH];

        while (fgets(line, sizeof(line), fp)!= NULL) {
            strcpy(option, line);
            strcat(questions[i].options[j], option);
            j++;

            if (j == MAX_OPTIONS) {
                break;
            }
        }

        questions[i].correct_answer = atoi(fgets(line, sizeof(line), fp));
        i++;
    }

    fclose(fp);
}

int main() {
    int num_questions, i, j, score = 0;
    Question questions[MAX_QUESTIONS];

    read_questions(questions);

    printf("Welcome to the Online Examination System!\n\n");

    num_questions = sizeof(questions) / sizeof(questions[0]);

    for (i = 0; i < num_questions; i++) {
        printf("Question %d: %s\n", i + 1, questions[i].question);

        for (j = 0; j < questions[i].correct_answer; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
    }

    printf("\nEnter your answers (one per line):\n");

    for (i = 0; i < num_questions; i++) {
        char answer[MAX_ANSWER_LENGTH];
        fgets(answer, sizeof(answer), stdin);

        if (strcmp(answer, questions[i].answer) == 0) {
            score++;
        }
    }

    if (score >= PASS_MARK) {
        printf("\nCongratulations! You passed the exam with a score of %d out of %d.\n", score, num_questions);
    } else {
        printf("\nSorry, you failed the exam with a score of %d out of %d.\n", score, num_questions);
    }

    return 0;
}