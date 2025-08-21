//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 3

typedef struct {
    int atomicNumber;
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double atomicWeight;
} Element;

Element elements[MAX_ELEMENTS] = {
    {1, "Hydrogen", "H", 1.008},
    {2, "Helium", "He", 4.0026},
    {3, "Lithium", "Li", 6.94},
    // Fill in the rest of the elements...
    {118, "Oganesson", "Og", 294}
};

int getQuestion(int *elementIdx) {
    *elementIdx = rand() % MAX_ELEMENTS;
    return elements[*elementIdx].atomicNumber; // return atomic number for the question
}

void displayQuestion(int atomicNumber) {
    printf("What is the name of the element with atomic number %d? \n", atomicNumber);
}

void checkAnswer(int elementIdx, const char *userAnswer) {
    if (strcasecmp(userAnswer, elements[elementIdx].name) == 0) {
        printf("Correct! %s (%s) is the element with atomic number %d.\n", 
               elements[elementIdx].name, elements[elementIdx].symbol, elements[elementIdx].atomicNumber);
    } else {
        printf("Incorrect! The correct answer is %s.\n", elements[elementIdx].name);
    }
}

void startQuiz() {
    int elementIdx, score = 0;
    char userAnswer[MAX_NAME_LENGTH];

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked to name elements by their atomic numbers.\n");
    printf("Type 'exit' to end the quiz.\n\n");

    for (int i = 0; i < 10; i++) {
        int atomicNumber = getQuestion(&elementIdx);
        displayQuestion(atomicNumber);

        printf("Your answer: ");
        fgets(userAnswer, MAX_NAME_LENGTH, stdin);

        // Remove newline character from user input
        userAnswer[strcspn(userAnswer, "\n")] = 0;

        if (strcasecmp(userAnswer, "exit") == 0) {
            printf("Exiting the quiz. Your final score is: %d out of %d\n", score, i);
            return;
        }

        checkAnswer(elementIdx, userAnswer);
        if (strcasecmp(userAnswer, elements[elementIdx].name) == 0) {
            score++;
        }
        printf("Current Score: %d out of %d\n\n", score, i + 1);
    }
    printf("Quiz completed! Your total score is: %d out of %d\n", score, 10);
}

int main() {
    srand(time(NULL)); // seed the random number generator
    startQuiz();
    return 0;
}