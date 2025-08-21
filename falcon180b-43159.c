//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 5

typedef struct {
    char question[100];
    char answer[MAX_ANSWERS][100];
    int correct_answer;
} question_t;

void read_questions(question_t questions[]) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("questions.txt", "r");

    if (fp == NULL) {
        printf("Error opening questions file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        strcpy(questions[i].question, line);
        i++;
    }

    for (int j = 0; j < i; j++) {
        char *token = strtok(questions[j].question, ":");
        int k = 0;

        while (token!= NULL) {
            strcpy(questions[j].answer[k], token);
            k++;
            token = strtok(NULL, ":");
        }

        questions[j].correct_answer = k - 1;
    }

    fclose(fp);
}

int main() {
    question_t questions[MAX_QUESTIONS];
    int num_questions, score = 0;
    char choice;

    read_questions(questions);
    printf("How many questions do you want to answer? ");
    scanf("%d", &num_questions);

    for (int i = 0; i < num_questions; i++) {
        printf("\nQuestion %d: %s\n", i+1, questions[i].question);
        for (int j = 0; j < questions[i].correct_answer+1; j++) {
            printf("%c. %s\n", (char)(j+'A'), questions[i].answer[j]);
        }
        printf("Enter your choice: ");
        scanf(" %c", &choice);
        if (tolower(choice) == tolower(questions[i].answer[questions[i].correct_answer])) {
            score++;
        }
    }

    printf("\nYour score is %d out of %d\n", score, num_questions);

    return 0;
}