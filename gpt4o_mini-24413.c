//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 10
#define MAX_NAME_LENGTH 20
#define HINTS_ENABLED 1

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[3];
    int atomicNumber;
} Element;

void initializeElements(Element elements[]) {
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

int askQuestion(Element e) {
    char userAnswer[MAX_NAME_LENGTH];

    printf("What is the name of the element with the symbol '%s'? ", e.symbol);
    fgets(userAnswer, MAX_NAME_LENGTH, stdin);
    userAnswer[strcspn(userAnswer, "\n")] = 0; // Remove newline character

    return strcmp(userAnswer, e.name) == 0;
}

void provideHint(Element e) {
#if HINTS_ENABLED
    char hint[50];
    snprintf(hint, sizeof(hint), "Hint: The atomic number of %s is %d.", e.name, e.atomicNumber);
    printf("%s\n", hint);
#endif
}

void startQuiz(Element elements[], int elementCount) {
    int score = 0;

    srand(time(0));
    for (int i = 0; i < 5; i++) {
        int randomIndex = rand() % elementCount;
        Element selectedElement = elements[randomIndex];

        if (!askQuestion(selectedElement)) {
            provideHint(selectedElement);
        } else {
            score++;
            printf("Correct! You get a point.\n");
        }
    }
    
    printf("Quiz completed! Your score: %d out of 5\n", score);
}

int main() {
    Element elements[MAX_ELEMENTS];
    initializeElements(elements);

    printf("Welcome to the Periodic Table Quiz!\n");
    startQuiz(elements, MAX_ELEMENTS);

    return 0;
}