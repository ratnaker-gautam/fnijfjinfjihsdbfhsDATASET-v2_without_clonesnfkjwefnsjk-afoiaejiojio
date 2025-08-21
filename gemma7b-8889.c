//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main() {

    // Generate a random number between 1-10 for the number of questions
    srand(time(NULL));
    int numQuestions = rand() % 10 + 1;

    // Create an array of questions
    char** questions = (char**)malloc(numQuestions * sizeof(char*));

    // Populate the questions
    for (int i = 0; i < numQuestions; i++) {
        questions[i] = (char*)malloc(256);
        sprintf(questions[i], "Question %d: Solve the following equation: %d + %d = %d", i + 1, rand() % 10 + 1, rand() % 10 + 1, rand() % 20 + 1);
    }

    // Display the questions
    for (int i = 0; i < numQuestions; i++) {
        printf("%s\n", questions[i]);
    }

    // Get the user's answers
    char** answers = (char**)malloc(numQuestions * sizeof(char*));

    // Store the answers
    for (int i = 0; i < numQuestions; i++) {
        answers[i] = (char*)malloc(256);
        scanf("%s", answers[i]);
    }

    // Check the answers
    int numCorrect = 0;
    for (int i = 0; i < numQuestions; i++) {
        char* solution = (char*)malloc(256);
        sprintf(solution, "The solution to the equation is: %d", rand() % 20 + 1);
        if (strcmp(answers[i], solution) == 0) {
            numCorrect++;
        }
    }

    // Display the results
    printf("You answered %d out of %d questions correctly.\n", numCorrect, numQuestions);

    // Free the memory
    for (int i = 0; i < numQuestions; i++) {
        free(questions[i]);
        free(answers[i]);
    }

    free(questions);
    free(answers);

    return 0;
}