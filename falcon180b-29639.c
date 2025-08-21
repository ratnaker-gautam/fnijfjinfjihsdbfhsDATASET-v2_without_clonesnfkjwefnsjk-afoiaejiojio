//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_ATTEMPTS 5
#define MAX_QUESTIONS 10
#define MAX_LENGTH 100

struct element {
    char symbol[MAX_LENGTH];
    char name[MAX_LENGTH];
};

struct element elements[MAX_ELEMENTS];

void init_elements() {
    FILE *fp;
    char line[MAX_LENGTH];

    fp = fopen("elements.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open elements.txt\n");
        exit(1);
    }

    int count = 0;
    while (fgets(line, MAX_LENGTH, fp)!= NULL) {
        sscanf(line, "%s %s", elements[count].symbol, elements[count].name);
        count++;
    }

    fclose(fp);
}

int main() {
    int num_correct = 0;
    int num_attempts = 0;
    int score = 0;

    srand(time(NULL));

    int num_questions = rand() % MAX_QUESTIONS + 1;
    printf("You will be asked %d questions.\n", num_questions);

    int question_index = 0;
    int question_score = 0;
    while (question_index < num_questions) {
        int element_index = rand() % MAX_ELEMENTS;
        struct element *element = &elements[element_index];

        char symbol[MAX_LENGTH];
        strcpy(symbol, element->symbol);
        for (int i = 0; i < strlen(symbol); i++) {
            if (symbol[i] >= 'A' && symbol[i] <= 'Z') {
                symbol[i] = '*';
            }
        }

        printf("Question %d: What element has the symbol %s?\n", question_index + 1, symbol);
        char input[MAX_LENGTH];
        fgets(input, MAX_LENGTH, stdin);

        if (strcmp(input, element->name) == 0) {
            num_correct++;
            question_score++;
        }

        num_attempts++;
        question_index++;
    }

    score = num_correct * 100 / num_questions;

    printf("You answered %d out of %d questions correctly (%d%% score).\n", num_correct, num_questions, score);

    return 0;
}