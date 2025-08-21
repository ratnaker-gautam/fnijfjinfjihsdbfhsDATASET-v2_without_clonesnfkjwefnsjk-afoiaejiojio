//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_ANSWERS 4

typedef struct Question {
    char question[255];
    char answers[MAX_ANSWERS][255];
    int correctAnswer;
} Question;

Question questions[] = {
    {"What is the capital of France?", {"Paris", "Rome", "London", "Berlin"}, 0},
    {"Which scientist invented the theory of relativity?", {"Albert Einstein", "Charles Darwin", "Isaac Newton", "Albert Galileo"}, 1},
    {"Which planet is the largest?", {"Jupiter", "Mars", "Earth", "Saturn"}, 2},
    {"What is the meaning of the word 'entrepreneur'?", {"A person who starts and manages a business", "A person who is always getting ahead", "A person who is always making money", "A person who is always working hard"}, 3},
    {"Which composer wrote the symphony 'Beethoven'?", {"Ludwig van Beethoven", "Wolfgang Amadeus Mozart", "Franz Schubert", "Giuseppe Verdi"}, 4}
};

int main() {
    time_t start_time = time(NULL);

    // Shuffle the questions
    srand(time(NULL));
    int numQuestions = rand() % MAX_QUESTIONS;

    // Display the questions
    printf("Question: %s\n", questions[numQuestions].question);

    // Get the user's answer
    char answer[MAX_ANSWERS];
    printf("Enter your answer: ");
    scanf("%s", answer);

    // Check if the answer is correct
    int isCorrect = (answer[0] == questions[numQuestions].answers[questions[numQuestions].correctAnswer][0]);

    // Display the results
    if (isCorrect) {
        printf("Your answer is correct.\n");
    } else {
        printf("Your answer is incorrect. The correct answer is: %s\n", questions[numQuestions].answers[questions[numQuestions].correctAnswer]);
    }

    time_t end_time = time(NULL);

    // Calculate the time taken
    int timeTaken = (end_time - start_time) * 1000;

    // Display the time taken
    printf("Time taken: %.2f seconds\n", timeTaken);

    return 0;
}