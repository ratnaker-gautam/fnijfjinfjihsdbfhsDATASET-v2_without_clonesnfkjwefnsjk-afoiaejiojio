//GEMINI-pro DATASET v1.0 Category: Periodic Table Quiz ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_QUESTIONS 10

typedef struct {
    int question_number;
    char *question;
    char *answer;
} Question;

Question questions[] = {
    {1, "What is the atomic number of hydrogen?", "1"},
    {2, "What is the symbol for gold?", "Au"},
    {3, "What is the name of the heaviest element?", "Oganesson"},
    {4, "What is the atomic mass of carbon?", "12.011"},
    {5, "What is the electron configuration of oxygen?", "1s2 2s2 2p4"},
    {6, "What is the oxidation state of nitrogen in nitric acid?", "+5"},
    {7, "What is the pH of a solution with a hydrogen ion concentration of 10^-7 M?", "7"},
    {8, "What is the boiling point of water at sea level?", "100 degrees Celsius"},
    {9, "What is the density of gold?", "19.3 g/cm^3"},
    {10, "What is the molar mass of sodium chloride?", "58.44 g/mol"}
};

void *ask_question(void *arg) {
    Question *question = (Question *)arg;
    char answer[100];

    printf("Question %d: %s\n", question->question_number, question->question);
    scanf("%s", answer);

    if (strcmp(answer, question->answer) == 0) {
        printf("Correct!\n");
    } else {
        printf("Incorrect. The correct answer is %s.\n", question->answer);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_QUESTIONS];
    int i;

    srand(time(NULL));

    // Shuffle the questions
    for (i = 0; i < NUM_QUESTIONS; i++) {
        int j = rand() % NUM_QUESTIONS;
        Question temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }

    // Create the threads
    for (i = 0; i < NUM_QUESTIONS; i++) {
        pthread_create(&threads[i], NULL, ask_question, &questions[i]);
    }

    // Join the threads
    for (i = 0; i < NUM_QUESTIONS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}