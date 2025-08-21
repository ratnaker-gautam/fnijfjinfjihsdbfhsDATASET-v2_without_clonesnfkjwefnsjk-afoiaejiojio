//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 30

typedef struct {
    char symbol[3];
    char name[MAX_NAME_LENGTH];
    int atomicNumber;
    float atomicMass;
} Element;

Element periodicTable[MAX_ELEMENTS];

void initializePeriodicTable() {
    // Initialize the periodic table with some data for demonstration
    strcpy(periodicTable[0].name, "Hydrogen");
    strcpy(periodicTable[0].symbol, "H");
    periodicTable[0].atomicNumber = 1;
    periodicTable[0].atomicMass = 1.008;

    strcpy(periodicTable[1].name, "Helium");
    strcpy(periodicTable[1].symbol, "He");
    periodicTable[1].atomicNumber = 2;
    periodicTable[1].atomicMass = 4.002602;

    strcpy(periodicTable[2].name, "Lithium");
    strcpy(periodicTable[2].symbol, "Li");
    periodicTable[2].atomicNumber = 3;
    periodicTable[2].atomicMass = 6.94;

    // ... Add other elements as necessary
    // For a complete quiz, you'd fill this out with all 118 elements
    strcpy(periodicTable[3].name, "Beryllium");
    strcpy(periodicTable[3].symbol, "Be");
    periodicTable[3].atomicNumber = 4;
    periodicTable[3].atomicMass = 9.012183;

    // Add more elements until MAX_ELEMENTS is filled
}

void askQuestion(int index) {
    char answer[10];
    printf("What is the chemical symbol for %s? ", periodicTable[index].name);
    scanf("%s", answer);
    
    if (strcmp(answer, periodicTable[index].symbol) == 0) {
        printf("Correct! The symbol for %s is indeed '%s'.\n", periodicTable[index].name, periodicTable[index].symbol);
    } else {
        printf("Sorry, that's incorrect. The correct symbol is '%s'.\n", periodicTable[index].symbol);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initializePeriodicTable();

    int score = 0;
    char choice;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Answer the following questions about chemical elements.\n");

    do {
        int randomIndex = rand() % MAX_ELEMENTS;
        while (periodicTable[randomIndex].name[0] == '\0') {
            // Skip empty entries as we may not have initialized all elements
            randomIndex = rand() % MAX_ELEMENTS;
        }

        askQuestion(randomIndex);

        printf("Do you want to continue? (y/n): ");
        scanf(" %c", &choice);
        
        if (choice == 'y' || choice == 'Y') {
            score++;
        } else {
            printf("Your final score is: %d\n", score);
            break;
        }

    } while (1);

    printf("Thank you for playing!\n");
    return 0;
}