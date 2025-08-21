//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold information about each element
typedef struct {
    char symbol[3];
    char name[20];
    int atomicNumber;
    float atomicWeight;
    char category[15];
} Element;

// Function to initialize the periodic table data
void initializePeriodicTable(Element elements[]) {
    // Sample data for the first 10 elements
    strcpy(elements[0].symbol, "H");
    strcpy(elements[0].name, "Hydrogen");
    elements[0].atomicNumber = 1;
    elements[0].atomicWeight = 1.008;
    strcpy(elements[0].category, "Nonmetal");

    strcpy(elements[1].symbol, "He");
    strcpy(elements[1].name, "Helium");
    elements[1].atomicNumber = 2;
    elements[1].atomicWeight = 4.0026;
    strcpy(elements[1].category, "Noble gas");

    strcpy(elements[2].symbol, "Li");
    strcpy(elements[2].name, "Lithium");
    elements[2].atomicNumber = 3;
    elements[2].atomicWeight = 6.94;
    strcpy(elements[2].category, "Alkali metal");

    strcpy(elements[3].symbol, "Be");
    strcpy(elements[3].name, "Beryllium");
    elements[3].atomicNumber = 4;
    elements[3].atomicWeight = 9.0122;
    strcpy(elements[3].category, "Alkaline earth metal");

    strcpy(elements[4].symbol, "B");
    strcpy(elements[4].name, "Boron");
    elements[4].atomicNumber = 5;
    elements[4].atomicWeight = 10.81;
    strcpy(elements[4].category, "Metalloid");

    strcpy(elements[5].symbol, "C");
    strcpy(elements[5].name, "Carbon");
    elements[5].atomicNumber = 6;
    elements[5].atomicWeight = 12.011;
    strcpy(elements[5].category, "Nonmetal");

    strcpy(elements[6].symbol, "N");
    strcpy(elements[6].name, "Nitrogen");
    elements[6].atomicNumber = 7;
    elements[6].atomicWeight = 14.007;
    strcpy(elements[6].category, "Nonmetal");

    strcpy(elements[7].symbol, "O");
    strcpy(elements[7].name, "Oxygen");
    elements[7].atomicNumber = 8;
    elements[7].atomicWeight = 15.999;
    strcpy(elements[7].category, "Nonmetal");

    strcpy(elements[8].symbol, "F");
    strcpy(elements[8].name, "Fluorine");
    elements[8].atomicNumber = 9;
    elements[8].atomicWeight = 18.998;
    strcpy(elements[8].category, "Nonmetal");

    strcpy(elements[9].symbol, "Ne");
    strcpy(elements[9].name, "Neon");
    elements[9].atomicNumber = 10;
    elements[9].atomicWeight = 20.180;
    strcpy(elements[9].category, "Noble gas");
}

// Function to handle the quiz question
void conductQuiz(Element elements[], int numElements) {
    int score = 0;
    char userAnswer[20];
    
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked questions about the first 10 elements.\n");
    
    for (int i = 0; i < numElements; i++) {
        printf("\nQuestion %d: What is the name of the element with the symbol '%s'?\n", 
                elements[i].atomicNumber, elements[i].symbol);
        
        printf("Your answer: ");
        fgets(userAnswer, 20, stdin);
        
        // Remove the newline character from the input
        userAnswer[strcspn(userAnswer, "\n")] = 0;
        
        if (strcasecmp(userAnswer, elements[i].name) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. The correct answer is %s.\n", elements[i].name);
        }
    }

    // Display final score
    printf("\nYour final score: %d/%d\n", score, numElements);
    printf("Thank you for playing!\n");
}

int main() {
    Element periodicTable[10];  // Create an array for the first 10 elements
    initializePeriodicTable(periodicTable);  // Initialize the data
    conductQuiz(periodicTable, 10);  // Conduct the quiz
    return 0;
}