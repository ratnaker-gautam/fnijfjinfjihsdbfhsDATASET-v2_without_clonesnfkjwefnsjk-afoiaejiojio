//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 10
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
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

void quizUser(Element elements[], int numQuestions) {
    int score = 0;
    int i;
    int questionType;
    char answer[MAX_NAME_LENGTH];

    for (i = 0; i < numQuestions; i++) {
        questionType = rand() % 2; // 0 for symbol, 1 for name
        int elementIndex = rand() % MAX_ELEMENTS;

        if (questionType == 0) {
            printf("Question %d: What is the symbol for %s? ", i + 1, elements[elementIndex].name);
            scanf("%s", answer);
            if (strcmp(answer, elements[elementIndex].symbol) == 0) {
                printf("Correct!\n");
                score++;
            } else {
                printf("Wrong! The correct symbol is %s.\n", elements[elementIndex].symbol);
            }
        } else {
            printf("Question %d: What is the name of the element with symbol %s? ", i + 1, elements[elementIndex].symbol);
            scanf("%s", answer);
            if (strcmp(answer, elements[elementIndex].name) == 0) {
                printf("Correct!\n");
                score++;
            } else {
                printf("Wrong! The correct name is %s.\n", elements[elementIndex].name);
            }
        }
    }

    printf("You scored %d out of %d.\n", score, numQuestions);
}

int main() {
    Element elements[MAX_ELEMENTS];
    int numQuestions;

    srand(time(NULL)); // Seed random number generator
    initializeElements(elements);

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("How many questions would you like to answer? ");
    scanf("%d", &numQuestions);

    if (numQuestions > 0) {
        quizUser(elements, numQuestions);
    } else {
        printf("Please enter a valid number of questions.\n");
    }

    printf("Thank you for playing!\n");
    return 0;
}