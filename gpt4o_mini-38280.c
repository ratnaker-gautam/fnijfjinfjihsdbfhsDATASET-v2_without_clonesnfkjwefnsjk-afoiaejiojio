//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define ELEMENTS_COUNT 10

const char* elements[ELEMENTS_COUNT][2] = {
    {"Hydrogen", "H"},
    {"Helium", "He"},
    {"Lithium", "Li"},
    {"Beryllium", "Be"},
    {"Boron", "B"},
    {"Carbon", "C"},
    {"Nitrogen", "N"},
    {"Oxygen", "O"},
    {"Fluorine", "F"},
    {"Neon", "Ne"}
};

typedef struct {
    int question_num;
    char user_answer[3];
} QuizInfo;

void* ask_question(void* info) {
    QuizInfo* quizInfo = (QuizInfo*)info;
    int idx = quizInfo->question_num;

    printf("Question %d: What is the chemical symbol for %s?\n", idx + 1, elements[idx][0]);
    printf("Your answer: ");
    fgets(quizInfo->user_answer, sizeof(quizInfo->user_answer), stdin);
    quizInfo->user_answer[strcspn(quizInfo->user_answer, "\n")] = 0;  // Remove newline character from input

    pthread_exit(NULL);
}

void* evaluate_answer(void* info) {
    QuizInfo* quizInfo = (QuizInfo*)info;
    int idx = quizInfo->question_num;

    if (strcmp(quizInfo->user_answer, elements[idx][1]) == 0) {
        printf("Correct!\n");
    } else {
        printf("Wrong! The correct answer is %s.\n", elements[idx][1]);
    }

    pthread_exit(NULL);
}

void run_quiz() {
    pthread_t question_threads[ELEMENTS_COUNT];
    pthread_t evaluation_threads[ELEMENTS_COUNT];
    QuizInfo quizInfo[ELEMENTS_COUNT];
    
    for (int i = 0; i < ELEMENTS_COUNT; i++) {
        quizInfo[i].question_num = i;

        // Create thread to ask the question
        pthread_create(&question_threads[i], NULL, ask_question, &quizInfo[i]);
    }

    for (int i = 0; i < ELEMENTS_COUNT; i++) {
        // Wait for the thread to finish asking questions
        pthread_join(question_threads[i], NULL);

        // Create thread to evaluate the answer
        pthread_create(&evaluation_threads[i], NULL, evaluate_answer, &quizInfo[i]);
    }

    for (int i = 0; i < ELEMENTS_COUNT; i++) {
        // Wait for the thread to finish evaluating answers
        pthread_join(evaluation_threads[i], NULL);
    }
}

int main() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked about the symbols of the first %d elements.\n", ELEMENTS_COUNT);
    printf("Let's get started!\n\n");
    
    run_quiz();

    printf("\nThank you for participating in the quiz!\n");
    return 0;
}