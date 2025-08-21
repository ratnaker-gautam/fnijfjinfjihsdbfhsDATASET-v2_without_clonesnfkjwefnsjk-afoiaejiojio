//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_QUESTIONS 5

// Structure to hold question and answer
typedef struct {
    char question[100];
    char answer[20];
} QuizQuestion;

// Array of questions
QuizQuestion quizQuestions[NUM_QUESTIONS] = {
    {"What is the chemical symbol for Hydrogen? ", "H"},
    {"What is the chemical symbol for Helium? ", "He"},
    {"What is the chemical symbol for Lithium? ", "Li"},
    {"What is the chemical symbol for Beryllium? ", "Be"},
    {"What is the chemical symbol for Carbon? ", "C"}
};

volatile int score = 0; // Score should be shared between threads
pthread_mutex_t lock;   // Mutex for score access

void* askQuestions(void* arg) {
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        printf("%s", quizQuestions[i].question);
        sleep(1); // Delay for user to be ready
    }
    return NULL;
}

void* getUserInput(void* arg) {
    char userAnswer[20];
    
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        printf("Your answer: ");
        fgets(userAnswer, sizeof(userAnswer), stdin);
        strtok(userAnswer, "\n"); // Remove newline character
        
        // Locking mutex to update the score
        pthread_mutex_lock(&lock);
        if (strcmp(userAnswer, quizQuestions[i].answer) == 0) {
            score++;
            printf("Correct!\n");
        } else {
            printf("Wrong! The correct answer was: %s\n", quizQuestions[i].answer);
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main() {
    pthread_t questionThread, inputThread;

    // Initialize the mutex
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex initialization failed\n");
        return 1;
    }

    // Create threads for asking questions and getting user input
    pthread_create(&questionThread, NULL, askQuestions, NULL);
    pthread_create(&inputThread, NULL, getUserInput, NULL);

    // Wait for threads to finish
    pthread_join(questionThread, NULL);
    pthread_join(inputThread, NULL);

    // Display final score
    printf("Your final score is: %d out of %d\n", score, NUM_QUESTIONS);

    // Destroy the mutex
    pthread_mutex_destroy(&lock);
    
    return 0;
}