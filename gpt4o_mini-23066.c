//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 10
#define ELEMENT_NAME_LENGTH 20
#define MAX_TRIES 3

typedef struct {
    int atomicNumber;
    char symbol[3];
    char name[ELEMENT_NAME_LENGTH];
} Element;

Element elements[MAX_ELEMENTS] = {
    {1, "H", "Hydrogen"},
    {6, "C", "Carbon"},
    {7, "N", "Nitrogen"},
    {8, "O", "Oxygen"},
    {9, "F", "Fluorine"},
    {26, "Fe", "Iron"},
    {29, "Cu", "Copper"},
    {47, "Ag", "Silver"},
    {79, "Au", "Gold"},
    {92, "U", "Uranium"},
};

void shuffleElements() {
    srand(time(0));
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        int j = rand() % MAX_ELEMENTS;
        Element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

void printInstructions() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Guess the chemical symbol for each element based on its atomic number.\n");
    printf("You have %d tries for each question. Good luck!\n\n", MAX_TRIES);
}

void askQuestion(int atomicNumber, const char *correctSymbol) {
    char userAnswer[3];
    int tries = 0;

    while (tries < MAX_TRIES) {
        printf("What is the chemical symbol for element with atomic number %d? ", atomicNumber);
        scanf("%s", userAnswer);

        if (strcmp(userAnswer, correctSymbol) == 0) {
            printf("Correct! 🎉\n\n");
            return;
        } else {
            printf("Incorrect! ❌ ");
            tries++;
            if (tries < MAX_TRIES) {
                printf("Try again.\n");
            }
        }
    }
    printf("The correct answer was: %s\n\n", correctSymbol);
}

int main() {
    shuffleElements();
    printInstructions();

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        askQuestion(elements[i].atomicNumber, elements[i].symbol);
    }

    printf("Thank you for playing the Periodic Table Quiz! 🎉\n");
    return 0;
}