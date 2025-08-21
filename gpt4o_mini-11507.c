//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 10

typedef struct {
    char name[20];
    char symbol[3];
    int atomicNumber;
} Element;

Element periodicTable[MAX_ELEMENTS] = {
    {"Hydrogen", "H", 1},
    {"Helium", "He", 2},
    {"Lithium", "Li", 3},
    {"Beryllium", "Be", 4},
    {"Carbon", "C", 6},
    {"Nitrogen", "N", 7},
    {"Oxygen", "O", 8},
    {"Fluorine", "F", 9},
    {"Neon", "Ne", 10},
    {"Sodium", "Na", 11}
};

void printWelcomeMessage() {
    printf("\n== Welcome to the Futuristic Periodic Table Quiz ==\n");
    printf("Test your knowledge about chemical elements and their properties!\n\n");
}

void askQuestion(int index) {
    printf("What is the symbol of %s? ", periodicTable[index].name);
}

int checkAnswer(int index, char *answer) {
    return strcmp(answer, periodicTable[index].symbol) == 0;
}

void startQuiz() {
    int score = 0;
    char answer[3];
    int questionsAsked [MAX_ELEMENTS] = {0};

    srand(time(NULL)); // seed random number generator

    printWelcomeMessage();

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        int randomIndex;

        // Find a unique random index
        while (1) {
            randomIndex = rand() % MAX_ELEMENTS;
            if (!questionsAsked[randomIndex]) {
                questionsAsked[randomIndex] = 1; // Mark as asked
                break;
            }
        }

        askQuestion(randomIndex);
        scanf("%2s", answer);

        if (checkAnswer(randomIndex, answer)) {
            printf("Correct! The symbol for %s is %s.\n", periodicTable[randomIndex].name, periodicTable[randomIndex].symbol);
            score++;
        } else {
            printf("Incorrect! The correct symbol for %s is %s.\n", periodicTable[randomIndex].name, periodicTable[randomIndex].symbol);
        }
        
        printf("Current Score: %d/%d\n\n", score, i + 1);
    }

    printf("Quiz completed!\nYour final score: %d/%d\n", score, MAX_ELEMENTS);
    printf("Thank you for playing!\n");
}

int main() {
    startQuiz();
    return 0;
}