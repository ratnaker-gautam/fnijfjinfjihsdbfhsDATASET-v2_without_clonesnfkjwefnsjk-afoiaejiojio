//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0)); // Seed the random number generator

    int numQuestions = 10; // Number of questions in the exam
    int numOptions = 4; // Number of options for each question
    char* question[numQuestions]; // Array to store the questions
    char* option[numOptions][numQuestions]; // Array to store the options for each question

    for (int i = 0; i < numQuestions; i++) {
        question[i] = (char*)malloc(50 * sizeof(char));
        sprintf(question[i], "Question %d: ", i + 1);
        option[0][i] = (char*)malloc(50 * sizeof(char));
        sprintf(option[0][i], "Option 1: ");
        option[1][i] = (char*)malloc(50 * sizeof(char));
        sprintf(option[1][i], "Option 2: ");
        option[2][i] = (char*)malloc(50 * sizeof(char));
        sprintf(option[2][i], "Option 3: ");
        option[3][i] = (char*)malloc(50 * sizeof(char));
        sprintf(option[3][i], "Option 4: ");
    }

    int correctAnswers = 0;
    int score = 0;

    for (int i = 0; i < numQuestions; i++) {
        char* choice = (char*)malloc(50 * sizeof(char));
        sprintf(choice, "What is your answer for question %d?", i + 1);

        int choiceNum = rand() % numOptions; // Generate a random choice number

        printf("%s\n", question[i]);
        printf("%s\n", option[choiceNum][i]);

        int choiceInt = rand() % numOptions; // Generate a random choice integer

        if (choiceInt == choiceNum) {
            printf("Correct!\n");
            correctAnswers++;
            score++;
        } else {
            printf("Incorrect.\n");
        }

        printf("%s\n", choice);
        printf("Your score is %d out of %d.\n", score, numQuestions);

        free(choice);
        free(option[choiceNum][i]);
    }

    printf("You scored %d out of %d.\n", correctAnswers, numQuestions);

    return 0;
}