//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4
#define MAX_NAME_LENGTH 50

// Struct to store question and answer information
typedef struct {
    char question[MAX_QUESTIONS][MAX_NAME_LENGTH];
    char answer[MAX_QUESTIONS][MAX_ANSWERS];
} question_t;

// Function to shuffle questions
void shuffle_questions(question_t *questions) {
    int i, j;
    char temp[MAX_NAME_LENGTH];
    for (i = 0; i < MAX_QUESTIONS; i++) {
        j = rand() % MAX_QUESTIONS;
        strcpy(temp, questions->question[i]);
        strcpy(questions->question[i], questions->question[j]);
        strcpy(questions->question[j], temp);
    }
}

// Function to check if the answer is correct
int check_answer(question_t *questions, char *answer) {
    int i;
    for (i = 0; i < MAX_ANSWERS; i++) {
        if (strcmp(answer, questions->answer[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Main function
int main() {
    // Declare variables
    question_t questions;
    char answer[MAX_ANSWERS];
    int score = 0;

    // Initialize questions
    strcpy(questions.question[0], "What is the capital of France?");
    strcpy(questions.answer[0], "Paris");
    strcpy(questions.question[1], "What is the capital of Japan?");
    strcpy(questions.answer[1], "Tokyo");
    strcpy(questions.question[2], "What is the capital of the United States?");
    strcpy(questions.answer[2], "Washington D.C.");

    // Shuffle questions
    shuffle_questions(&questions);

    // Print questions
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%s\n", questions.question[i]);
    }

    // Get answers
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        scanf("%s", answer);
        if (check_answer(&questions, answer)) {
            score++;
        }
    }

    // Print score
    printf("Your score is %d out of %d\n", score, MAX_QUESTIONS);

    return 0;
}