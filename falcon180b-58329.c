//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_ANSWERS 26
#define PASS_PERCENTAGE 60

// Structure for a question
typedef struct {
    char question[100];
    char options[MAX_OPTIONS][100];
    char answer[MAX_ANSWERS];
} Question;

// Function to check if the given answer is correct
bool checkAnswer(char* givenAnswer, char* correctAnswer) {
    int i, j;
    for (i = 0; i < strlen(givenAnswer); i++) {
        givenAnswer[i] = tolower(givenAnswer[i]);
    }
    for (j = 0; j < strlen(correctAnswer); j++) {
        correctAnswer[j] = tolower(correctAnswer[j]);
    }
    if (strcmp(givenAnswer, correctAnswer) == 0) {
        return true;
    } else {
        return false;
    }
}

// Function to generate a random number
int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print the score
void printScore(int correctAnswers, int totalQuestions) {
    int percentage = (correctAnswers * 100) / totalQuestions;
    printf("You got %d out of %d questions correct.\n", correctAnswers, totalQuestions);
    printf("Your score is %d%%.\n", percentage);
}

// Function to run the exam
void runExam(Question questions[], int numQuestions) {
    int i, correctAnswers = 0;
    for (i = 0; i < numQuestions; i++) {
        printf("Question %d: %s\n", i + 1, questions[i].question);
        int numOptions = randInt(1, MAX_OPTIONS);
        int correctOptionIndex = randInt(0, numOptions - 1);
        int j;
        for (j = 0; j < numOptions; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        char givenAnswer[MAX_ANSWERS];
        scanf("%s", givenAnswer);
        if (checkAnswer(givenAnswer, questions[i].answer)) {
            correctAnswers++;
        }
    }
    printScore(correctAnswers, numQuestions);
}

// Main function
int main() {
    Question questions[MAX_QUESTIONS];
    int numQuestions = 0;

    // Add questions
    strcpy(questions[numQuestions].question, "What is the capital of France? ");
    strcpy(questions[numQuestions].answer, "Paris");
    strcpy(questions[numQuestions].options[0], "London");
    strcpy(questions[numQuestions].options[1], "Paris");
    strcpy(questions[numQuestions].options[2], "Berlin");
    numQuestions++;

    strcpy(questions[numQuestions].question, "What is the tallest mountain in the world? ");
    strcpy(questions[numQuestions].answer, "Mount Everest");
    strcpy(questions[numQuestions].options[0], "K2");
    strcpy(questions[numQuestions].options[1], "Mount Kilimanjaro");
    strcpy(questions[numQuestions].options[2], "Mount Everest");
    numQuestions++;

    // Run the exam
    runExam(questions, numQuestions);

    return 0;
}