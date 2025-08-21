//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ELEMENTS 10

typedef struct {
    char name[20];
    char symbol[3];
    int atomicNumber;
} Element;

void initializeElements(Element *elements) {
    // Initializing some elements of the periodic table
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

void askQuestion(Element *elements, int index) {
    char answer[3];

    printf("\nWhat is the symbol for %s (Atomic Number: %d)? ", elements[index].name, elements[index].atomicNumber);
    scanf("%2s", answer);

    if (strcasecmp(answer, elements[index].symbol) == 0) {
        printf("Correct! The symbol for %s is %s.\n", elements[index].name, elements[index].symbol);
    } else {
        printf("Oops! The correct symbol is %s.\n", elements[index].symbol);
    }
}

void showResults(int score, int total) {
    printf("\nQuiz Completed! You scored %d out of %d.\n", score, total);
    if (score == total) {
        printf("Perfect Score! You're a chemistry master!\n");
    } else if (score >= total / 2) {
        printf("Good job! Keep learning more about the elements.\n");
    } else {
        printf("No worries! Every expert was once a beginner. Try again!\n");
    }
}

int main() {
    Element elements[MAX_ELEMENTS];
    initializeElements(elements);

    int score = 0;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be quizzed on the first %d elements of the periodic table.\n", MAX_ELEMENTS);
    
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        askQuestion(elements, i);
        
        if (strcasecmp(elements[i].symbol, elements[i].symbol) == 0) {
            score++;
        }
    }

    showResults(score, MAX_ELEMENTS);

    printf("\nThank you for participating in the quiz! Keep exploring the wonders of chemistry.\n");

    return 0;
}