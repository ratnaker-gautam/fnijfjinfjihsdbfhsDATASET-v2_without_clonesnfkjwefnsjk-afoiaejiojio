//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_ANSWERS 4

typedef struct Question {
    char question[256];
    char answers[MAX_ANSWERS][256];
    int correctAnswer;
} Question;

Question questions[] = {
    {"What is the meaning of the word 'entrepreneur'?", {"a. A person who is good at business", "b. A person who is always getting ahead", "c. A person who is willing to take risks", "d. A person who is creative"}, 1},
    {"What is the capital of France?", {"a. Paris", "b. London", "c. Rome", "d. Brussels"}, 2},
    {"What is the sound of one hand clapping?", {"a. Tick-tock", "b. Silence", "c. A hum", "d. None"}, 3},
    {"What is the most common color of the sky?", {"a. Red", "b. Blue", "c. Green", "d. Yellow"}, 4},
    {"What is the sound of a goose flying?", {"a. Honk honk", "b. Squawk", "c. Beep beep", "d. All of the above"}, 5},
    {"What is the meaning of the word 'entrepreneur'?", {"a. A person who is good at business", "b. A person who is always getting ahead", "c. A person who is willing to take risks", "d. A person who is creative"}, 1},
    {"What is the capital of France?", {"a. Paris", "b. London", "c. Rome", "d. Brussels"}, 2},
    {"What is the sound of one hand clapping?", {"a. Tick-tock", "b. Silence", "c. A hum", "d. None"}, 3},
    {"What is the most common color of the sky?", {"a. Red", "b. Blue", "c. Green", "d. Yellow"}, 4},
    {"What is the sound of a goose flying?", {"a. Honk honk", "b. Squawk", "c. Beep beep", "d. All of the above"}, 5},
};

int main() {
    int i, score = 0, timeLeft = 60;
    time_t startTime = time(NULL);

    // Shuffle the questions
    srand(time(NULL));
    for (i = 0; i < MAX_QUESTIONS; i++) {
        int index = rand() % MAX_QUESTIONS;
        Question temp = questions[i];
        questions[i] = questions[index];
        questions[index] = temp;
    }

    // Start the exam
    for (i = 0; i < MAX_QUESTIONS; i++) {
        printf("%s\n", questions[i].question);

        // Get the answer
        char answer[MAX_ANSWERS];
        scanf("%s", answer);

        // Check if the answer is correct
        if (strcmp(answer, questions[i].answers[questions[i].correctAnswer]) == 0) {
            score++;
        }

        // Time left
        timeLeft--;
        if (timeLeft == 0) {
            break;
        }
    }

    // End the exam

    // Print the results
    printf("Your score: %d out of %d\n", score, MAX_QUESTIONS);
    printf("Time left: %d seconds\n", timeLeft);

    return 0;
}