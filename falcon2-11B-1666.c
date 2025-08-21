//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_MARKS 100
#define MAX_QUESTIONS 10

struct exam {
    char name[MAX_LENGTH];
    int marks[MAX_QUESTIONS];
};

struct question {
    char question[MAX_LENGTH];
    char answer[MAX_LENGTH];
};

struct exam exam[MAX_QUESTIONS];
struct question question[MAX_QUESTIONS];
int marks[MAX_QUESTIONS];
int current_question = 0;

int main() {
    srand(time(NULL));

    printf("Welcome to the Online Examination System!\n");

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        strcpy(exam[i].name, "Question ");
        strcat(exam[i].name, i + 1);

        strcpy(question[i].question, "What is the capital of France?");
        strcpy(question[i].answer, "Paris");

        marks[i] = rand() % MAX_MARKS;
    }

    printf("Start the examination:\n");

    while (current_question < MAX_QUESTIONS) {
        printf("%s:\n", exam[current_question].name);
        printf("%s\n", question[current_question].question);
        printf("%s\n", question[current_question].answer);

        int answer = scanf("%d", &marks[current_question]);

        if (answer == EOF) {
            printf("Invalid answer.\n");
        } else if (answer!= marks[current_question]) {
            printf("Incorrect answer.\n");
        } else {
            printf("Correct answer.\n");
        }

        current_question++;
    }

    printf("Examination completed.\n");

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%s - %d/%d (%d%)\n", exam[i].name, marks[i], MAX_MARKS, (int) (marks[i] / MAX_MARKS * 100));
    }

    return 0;
}