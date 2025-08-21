//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_QUESTION 10
#define MAX_ANSWER 4
#define MAX_OPTION 10

typedef struct {
    char question[MAX_QUESTION];
    char answer[MAX_ANSWER];
} question_t;

typedef struct {
    char option[MAX_OPTION];
    int correct;
} option_t;

question_t questions[MAX_QUESTION];
int num_questions;

option_t options[MAX_OPTION];
int num_options;

int main() {
    printf("Welcome to the Online Examination System!\n");

    // Load questions and options from file
    load_questions();

    // Display questions and options
    for (int i = 0; i < num_questions; i++) {
        printf("Question %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < num_options; j++) {
            printf("Option %d: %s\n", j + 1, options[j].option);
        }
    }

    // Get user's answer
    int user_answer;
    printf("Enter your answer: ");
    scanf("%d", &user_answer);

    // Check if user's answer is correct
    bool correct = false;
    for (int j = 0; j < num_options; j++) {
        if (options[j].correct == user_answer) {
            correct = true;
            break;
        }
    }

    // Display result
    if (correct) {
        printf("Correct answer!\n");
    } else {
        printf("Incorrect answer.\n");
    }

    return 0;
}

void load_questions() {
    FILE *fp;
    char filename[MAX_QUESTION];
    sprintf(filename, "questions.txt");
    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: could not open questions file.\n");
        exit(1);
    }

    num_questions = 0;
    while (fscanf(fp, "%s", questions[num_questions].question)!= EOF) {
        num_questions++;
    }

    fclose(fp);

    fp = fopen("options.txt", "r");

    if (fp == NULL) {
        printf("Error: could not open options file.\n");
        exit(1);
    }

    num_options = 0;
    while (fscanf(fp, "%s %d", options[num_options].option, &options[num_options].correct)!= EOF) {
        num_options++;
    }

    fclose(fp);
}