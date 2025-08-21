//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_ANSWERS 100

typedef struct {
    char question[100];
    char option1[50];
    char option2[50];
    char option3[50];
    char option4[50];
    char answer[3];
} question_t;

void read_questions(question_t questions[]) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("questions.txt", "r");
    if (fp == NULL) {
        printf("Error opening questions file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL && i < MAX_QUESTIONS) {
        strcpy(questions[i].question, line);
        fgets(line, sizeof(line), fp);
        strcpy(questions[i].option1, line);
        fgets(line, sizeof(line), fp);
        strcpy(questions[i].option2, line);
        fgets(line, sizeof(line), fp);
        strcpy(questions[i].option3, line);
        fgets(line, sizeof(line), fp);
        strcpy(questions[i].option4, line);
        fgets(line, sizeof(line), fp);
        strcpy(questions[i].answer, line);
        i++;
    }

    fclose(fp);
}

int main() {
    question_t questions[MAX_QUESTIONS];
    int num_questions, num_correct, i;

    read_questions(questions);
    num_questions = i;

    printf("Welcome to the Online Examination System.\n");
    printf("You will be asked %d questions.\n", num_questions);

    for (i = 0; i < num_questions; i++) {
        printf("%s\n", questions[i].question);
        printf("A. %s\n", questions[i].option1);
        printf("B. %s\n", questions[i].option2);
        printf("C. %s\n", questions[i].option3);
        printf("D. %s\n", questions[i].option4);

        char answer[3];
        scanf("%s", answer);

        if (strcmp(answer, questions[i].answer) == 0) {
            num_correct++;
        }
    }

    printf("\nYou answered %d out of %d questions correctly.\n", num_correct, num_questions);

    return 0;
}