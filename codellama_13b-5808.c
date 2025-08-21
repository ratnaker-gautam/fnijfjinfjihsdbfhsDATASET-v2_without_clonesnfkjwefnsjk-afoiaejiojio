//Code Llama-13B DATASET v1.0 Category: Terminal Based Game ; Style: genius
// Genius Game

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of questions and the maximum number of chances
#define NUM_QUESTIONS 10
#define MAX_CHANCES 3

// Define the questions and answers
char *questions[NUM_QUESTIONS] = {
    "What is the capital of France?",
    "What is the largest planet in our solar system?",
    "What is the smallest country in the world?",
    "What is the largest living species of lizard?",
    "What is the largest mammal on Earth?",
    "What is the largest flower in the world?",
    "What is the largest tree in the world?",
    "What is the largest waterfall in the world?",
    "What is the largest mountain range in the world?",
    "What is the largest volcano in the world?"
};

char *answers[NUM_QUESTIONS] = {
    "Paris",
    "Jupiter",
    "Vatican City",
    "King Cobra",
    "Blue Whale",
    "Rafflesia arnoldii",
    "BR-591",
    "Victoria Falls",
    "The Andes",
    "Mount Etna"
};

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the number of correct answers and the number of chances
    int num_correct = 0;
    int num_chances = MAX_CHANCES;

    // Loop through the questions
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        // Print the question
        printf("%s\n", questions[i]);

        // Get the user's answer
        char user_answer[100];
        fgets(user_answer, 100, stdin);

        // Check if the answer is correct
        if (strcmp(user_answer, answers[i]) == 0) {
            // Increment the number of correct answers
            num_correct++;
        } else {
            // Decrement the number of chances
            num_chances--;

            // Check if the user has no more chances
            if (num_chances == 0) {
                // Print the correct answer
                printf("The correct answer is: %s\n", answers[i]);

                // End the game
                break;
            }
        }
    }

    // Print the final score
    printf("You scored %d out of %d.\n", num_correct, NUM_QUESTIONS);

    return 0;
}