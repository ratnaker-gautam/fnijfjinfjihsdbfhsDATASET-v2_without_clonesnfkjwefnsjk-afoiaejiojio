//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118

typedef struct {
    char name[30];
    char symbol[3];
    int atomicNumber;
} Element;

Element periodicTable[MAX_ELEMENTS];

void initializePeriodicTable() {
    // Adding first 10 elements for simplicity
    strcpy(periodicTable[0].name, "Hydrogen");
    strcpy(periodicTable[0].symbol, "H");
    periodicTable[0].atomicNumber = 1;

    strcpy(periodicTable[1].name, "Helium");
    strcpy(periodicTable[1].symbol, "He");
    periodicTable[1].atomicNumber = 2;

    strcpy(periodicTable[2].name, "Lithium");
    strcpy(periodicTable[2].symbol, "Li");
    periodicTable[2].atomicNumber = 3;

    strcpy(periodicTable[3].name, "Beryllium");
    strcpy(periodicTable[3].symbol, "Be");
    periodicTable[3].atomicNumber = 4;

    strcpy(periodicTable[4].name, "Boron");
    strcpy(periodicTable[4].symbol, "B");
    periodicTable[4].atomicNumber = 5;

    strcpy(periodicTable[5].name, "Carbon");
    strcpy(periodicTable[5].symbol, "C");
    periodicTable[5].atomicNumber = 6;

    strcpy(periodicTable[6].name, "Nitrogen");
    strcpy(periodicTable[6].symbol, "N");
    periodicTable[6].atomicNumber = 7;

    strcpy(periodicTable[7].name, "Oxygen");
    strcpy(periodicTable[7].symbol, "O");
    periodicTable[7].atomicNumber = 8;

    strcpy(periodicTable[8].name, "Fluorine");
    strcpy(periodicTable[8].symbol, "F");
    periodicTable[8].atomicNumber = 9;

    strcpy(periodicTable[9].name, "Neon");
    strcpy(periodicTable[9].symbol, "Ne");
    periodicTable[9].atomicNumber = 10;
}

void shuffleElements(int *order, int size) {
    for (int i = 0; i < size; i++) {
        order[i] = i;
    }
    for (int i = 0; i < size; i++) {
        int j = rand() % size;
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }
}

void quizUser(int *order, int size) {
    int score = 0;
    char userSymbol[3];
    char userName[30];

    printf("Welcome to the Periodic Table Quiz! Type 'exit' to quit.\n");
    for (int i = 0; i < size; i++) {
        int index = order[i];
        printf("What is the symbol of %s? ", periodicTable[index].name);
        scanf("%s", userSymbol);
        
        if (strcmp(userSymbol, "exit") == 0) {
            break;
        }
        
        if (strcmp(userSymbol, periodicTable[index].symbol) == 0) {
            score++;
            printf("Correct!\n");
        } else {
            printf("Incorrect! The correct symbol is %s.\n", periodicTable[index].symbol);
        }
    }
    
    printf("Your final score is: %d out of %d\n", score, size);
}

void startQuiz() {
    srand(time(NULL));
    int order[MAX_ELEMENTS];
    shuffleElements(order, 10); // Quiz on first 10 elements
    quizUser(order, 10);
}

int main() {
    initializePeriodicTable();
    startQuiz();
    return 0;
}