//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 10
#define MAX_LENGTH 50

typedef struct Element {
    char name[MAX_LENGTH];
    char symbol[3];
    int atomicNumber;
} Element;

void initializeElements(Element elements[]) {
    // Initialize an array of elements (simplified)
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    elements[0].atomicNumber = 1;

    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    elements[1].atomicNumber = 2;

    strcpy(elements[2].name, "Lithium");
    strcpy(elements[2].symbol, "Li");
    elements[2].atomicNumber = 3;

    strcpy(elements[3].name, "Beryllium");
    strcpy(elements[3].symbol, "Be");
    elements[3].atomicNumber = 4;

    strcpy(elements[4].name, "Boron");
    strcpy(elements[4].symbol, "B");
    elements[4].atomicNumber = 5;

    strcpy(elements[5].name, "Carbon");
    strcpy(elements[5].symbol, "C");
    elements[5].atomicNumber = 6;

    strcpy(elements[6].name, "Nitrogen");
    strcpy(elements[6].symbol, "N");
    elements[6].atomicNumber = 7;

    strcpy(elements[7].name, "Oxygen");
    strcpy(elements[7].symbol, "O");
    elements[7].atomicNumber = 8;

    strcpy(elements[8].name, "Fluorine");
    strcpy(elements[8].symbol, "F");
    elements[8].atomicNumber = 9;

    strcpy(elements[9].name, "Neon");
    strcpy(elements[9].symbol, "Ne");
    elements[9].atomicNumber = 10;
}

void shuffleElements(Element elements[], int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

void askQuestion(Element element, int questionType) {
    if (questionType == 0) {
        printf("What is the symbol of %s? ", element.name);
    } else {
        printf("What is the atomic number of %s? ", element.name);
    }
}

int main() {
    Element elements[NUM_ELEMENTS];
    initializeElements(elements);
    shuffleElements(elements, NUM_ELEMENTS);

    int score = 0;
    int questionType, answer;

    printf("Welcome to the Crazy Periodic Table Quiz!\n");
    printf("Can you amaze yourself with your knowledge of elements?\n\n");

    for (int i = 0; i < NUM_ELEMENTS; i++) {
        questionType = rand() % 2;  // Randomly choose a question type (0 or 1)

        askQuestion(elements[i], questionType);

        if (questionType == 0) {
            char userInput[3];
            scanf("%s", userInput);
            if (strcmp(userInput, elements[i].symbol) == 0) {
                printf("Wow! Correct answer! 🎉\n");
                score++;
            } else {
                printf("Oops! The correct answer is %s.\n", elements[i].symbol);
            }
        } else {
            scanf("%d", &answer);
            if (answer == elements[i].atomicNumber) {
                printf("Brilliant! Correct answer! 🎉\n");
                score++;
            } else {
                printf("Yikes! The correct answer is %d.\n", elements[i].atomicNumber);
            }
        }
        printf("\n");
    }

    printf("Quiz Over! Your final score is: %d out of %d\n", score, NUM_ELEMENTS);
    printf("Thanks for playing the Crazy Periodic Table Quiz! 🎊\n");

    return 0;
}