//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ELEMENTS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[3];
    int atomicNumber;
    float atomicWeight;
} Element;

// Function to initialize a list of elements
void initializeElements(Element elements[]) {
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    elements[0].atomicNumber = 1;
    elements[0].atomicWeight = 1.008;
    
    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    elements[1].atomicNumber = 2;
    elements[1].atomicWeight = 4.0026;

    strcpy(elements[2].name, "Lithium");
    strcpy(elements[2].symbol, "Li");
    elements[2].atomicNumber = 3;
    elements[2].atomicWeight = 6.94;

    strcpy(elements[3].name, "Beryllium");
    strcpy(elements[3].symbol, "Be");
    elements[3].atomicNumber = 4;
    elements[3].atomicWeight = 9.0122;

    strcpy(elements[4].name, "Boron");
    strcpy(elements[4].symbol, "B");
    elements[4].atomicNumber = 5;
    elements[4].atomicWeight = 10.81;

    strcpy(elements[5].name, "Carbon");
    strcpy(elements[5].symbol, "C");
    elements[5].atomicNumber = 6;
    elements[5].atomicWeight = 12.011;

    strcpy(elements[6].name, "Nitrogen");
    strcpy(elements[6].symbol, "N");
    elements[6].atomicNumber = 7;
    elements[6].atomicWeight = 14.007;

    strcpy(elements[7].name, "Oxygen");
    strcpy(elements[7].symbol, "O");
    elements[7].atomicNumber = 8;
    elements[7].atomicWeight = 15.999;

    strcpy(elements[8].name, "Fluorine");
    strcpy(elements[8].symbol, "F");
    elements[8].atomicNumber = 9;
    elements[8].atomicWeight = 18.998;

    strcpy(elements[9].name, "Neon");
    strcpy(elements[9].symbol, "Ne");
    elements[9].atomicNumber = 10;
    elements[9].atomicWeight = 20.180;
}

// Function to conduct a quiz
void conductQuiz(Element elements[], int numElements) {
    int score = 0;
    int correctAnswer;
    char userAnswer[3];

    for (int i = 0; i < numElements; i++) {
        int randomIndex = rand() % numElements;
        correctAnswer = elements[randomIndex].atomicNumber;

        printf("\nQuiz Time! What is the atomic number of %s (symbol: %s)?\n", 
               elements[randomIndex].name, elements[randomIndex].symbol);
        printf("Your answer: ");
        scanf("%s", userAnswer);

        if (atoi(userAnswer) == correctAnswer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect! The correct answer is %d.\n", correctAnswer);
        }
    }

    printf("\nYou've completed the quiz! Your score: %d out of %d\n", score, numElements);
}

int main() {
    srand(time(NULL));
    Element elements[MAX_ELEMENTS];

    initializeElements(elements);
    conductQuiz(elements, MAX_ELEMENTS);

    return 0;
}