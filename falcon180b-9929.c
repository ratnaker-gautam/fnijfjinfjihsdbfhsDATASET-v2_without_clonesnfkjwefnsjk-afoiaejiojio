//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

int main() {
    int numElements, numQuestions, numCorrect, i, j, randNum, userAnswer;
    char element[3][10], correctAnswer[10];
    char userInput[20];
    int elementIndex;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Initialize variables
    numElements = 118;
    numQuestions = 10;
    numCorrect = 0;

    // Populate the element array with random elements
    for (i = 0; i < numElements; i++) {
        randNum = rand() % numElements;
        strcpy(element[0], "");
        strcpy(element[1], "");
        strcpy(element[2], "");
        for (j = 0; j < 3; j++) {
            if (randNum < 10) {
                sprintf(element[j], "%d", randNum);
            } else if (randNum < 100) {
                sprintf(element[j], "%d", randNum);
            } else {
                sprintf(element[j], "%d", randNum);
            }
        }
    }

    // Loop through numQuestions number of times
    for (i = 0; i < numQuestions; i++) {
        // Generate a random number between 0 and numElements - 1
        randNum = rand() % numElements;

        // Get the correct answer for the randomly selected element
        strcpy(correctAnswer, "");
        for (j = 0; j < 3; j++) {
            if (randNum < 10) {
                sprintf(correctAnswer, "%d", randNum);
            } else if (randNum < 100) {
                sprintf(correctAnswer, "%d", randNum);
            } else {
                sprintf(correctAnswer, "%d", randNum);
            }
        }

        // Get the user's input for the selected element
        printf("Question %d: What is the symbol for element %s?\n", i+1, element[0]);
        fgets(userInput, 20, stdin);
        userInput[strcspn(userInput, "\n")] = '\0';
        if (strcmp(userInput, correctAnswer) == 0) {
            numCorrect++;
        }
    }

    // Print the user's score
    printf("You got %d out of %d questions correct.\n", numCorrect, numQuestions);

    return 0;
}