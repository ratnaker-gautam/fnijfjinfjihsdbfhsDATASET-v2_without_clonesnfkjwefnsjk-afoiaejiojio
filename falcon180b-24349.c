//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4
#define MAX_OPTIONS 4

typedef struct {
    char question[100];
    char answers[MAX_ANSWERS][100];
    char correct_answer[100];
} question_t;

typedef struct {
    int num_questions;
    int score;
    int time_taken;
} result_t;

void generate_questions(question_t questions[], int num_questions) {
    for (int i = 0; i < num_questions; i++) {
        sprintf(questions[i].question, "Question %d", i+1);
        for (int j = 0; j < MAX_ANSWERS; j++) {
            sprintf(questions[i].answers[j], "Answer %d", j+1);
        }
        sprintf(questions[i].correct_answer, "Correct Answer");
    }
}

int main() {
    srand(time(NULL));
    question_t questions[MAX_QUESTIONS];
    generate_questions(questions, MAX_QUESTIONS);

    int num_questions = rand() % MAX_QUESTIONS + 1;
    question_t *selected_questions = malloc(num_questions * sizeof(question_t));
    for (int i = 0; i < num_questions; i++) {
        selected_questions[i] = questions[rand() % MAX_QUESTIONS];
    }

    result_t result;
    result.num_questions = num_questions;
    result.score = 0;
    result.time_taken = 0;

    int correct_answers = 0;
    int total_answers = 0;

    for (int i = 0; i < num_questions; i++) {
        printf("%s\n", selected_questions[i].question);
        for (int j = 0; j < MAX_ANSWERS; j++) {
            printf("%d. %s\n", j+1, selected_questions[i].answers[j]);
        }
        int user_answer;
        scanf("%d", &user_answer);

        if (user_answer == 0) {
            correct_answers++;
        }

        total_answers++;
    }

    result.score = (float)correct_answers / total_answers * 100;
    result.time_taken = rand() % 60;

    printf("You got %d out of %d questions correct (%d%%).\n", correct_answers, num_questions, result.score);
    printf("Your score is %.2f%% and you took %d seconds to complete the exam.\n", result.score, result.time_taken);

    return 0;
}