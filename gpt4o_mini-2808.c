//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[3];
    int atomicNumber;
    double atomicWeight;
} Element;

Element periodicTable[MAX_ELEMENTS] = {
    {"Hydrogen", "H", 1, 1.008},
    {"Helium", "He", 2, 4.0026},
    {"Lithium", "Li", 3, 6.94},
    // ... Fill in the rest of the elements ...
    {"Oganesson", "Og", 118, 294}
};

void displayQuizIntro() {
    printf("Welcome to the C Periodic Table Quiz!\n");
    printf("You will be given a series of questions about the periodic table. Let's get started!\n\n");
}

void askQuestion(int questionIndex) {
    printf("Question %d:\n", questionIndex + 1);
    printf("What is the symbol for %s?\n", periodicTable[questionIndex].name);
}

char* getUserInput() {
    char *input = malloc(3 * sizeof(char));
    if (input == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    fgets(input, 3, stdin);
    while (getchar() != '\n'); // Clear the input buffer
    return input;
}

int checkAnswer(int questionIndex, char *userAnswer) {
    if (strcmp(userAnswer, periodicTable[questionIndex].symbol) == 0) {
        printf("Correct!\n\n");
        return 1;
    } else {
        printf("Wrong! The correct answer is %s.\n\n", periodicTable[questionIndex].symbol);
        return 0;
    }
}

void runQuiz() {
    int score = 0;
    int numberOfQuestions = 10; // Adjust based on available elements
    int indices[MAX_ELEMENTS] = {0}; // Array to hold selected indices
    for (int i = 0; i < numberOfQuestions; i++) {
        int randomIndex;
        int unique;
        do {
            unique = 1;
            randomIndex = rand() % MAX_ELEMENTS;
            for (int j = 0; j < i; j++) {
                if (indices[j] == randomIndex) {
                    unique = 0;
                    break;
                }
            }
        } while (!unique);
        indices[i] = randomIndex;

        askQuestion(randomIndex);
        char *userAnswer = getUserInput();
        score += checkAnswer(randomIndex, userAnswer);
        free(userAnswer);
    }
    
    printf("Your final score is: %d out of %d\n", score, numberOfQuestions);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    displayQuizIntro();
    runQuiz();
    
    printf("Thank you for participating in the C Periodic Table Quiz! Goodbye!\n");
    return 0;
}