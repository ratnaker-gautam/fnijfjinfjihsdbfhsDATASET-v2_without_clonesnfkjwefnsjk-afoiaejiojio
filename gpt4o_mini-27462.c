//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define BUFFER_SIZE 256

typedef struct {
    char name[30];
    char symbol[3];
    int atomicNumber;
    float atomicWeight;
    char classification[20];
} Element;

Element periodicTable[MAX_ELEMENTS];

// Function prototypes
void initializePeriodicTable();
void displayMenu();
void searchElement();
void displayElementDetails(int atomicNumber);
void randomQuiz();

int main() {
    initializePeriodicTable();
    int choice;

    do {
        displayMenu();
        printf("Enter your choice (1-4, 0 to exit): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                searchElement();
                break;
            case 2:
                randomQuiz();
                break;
            case 0:
                printf("Exiting the program. Thank you for visiting the Quantum Periodic Table!\n");
                break;
            default:
                printf("Invalid choice! Please pick a valid option.\n");
        }
    } while (choice != 0);

    return 0;
}

void initializePeriodicTable() {
    // Simulated initialization of the periodic table
    strcpy(periodicTable[0].name, "Hydrogen");
    strcpy(periodicTable[0].symbol, "H");
    periodicTable[0].atomicNumber = 1;
    periodicTable[0].atomicWeight = 1.008;
    strcpy(periodicTable[0].classification, "Non-metal");

    strcpy(periodicTable[1].name, "Helium");
    strcpy(periodicTable[1].symbol, "He");
    periodicTable[1].atomicNumber = 2;
    periodicTable[1].atomicWeight = 4.0026;
    strcpy(periodicTable[1].classification, "Noble Gas");
    
    // Initialize more elements up to atomic number 118...

    strcpy(periodicTable[117].name, "Oganesson");
    strcpy(periodicTable[117].symbol, "Og");
    periodicTable[117].atomicNumber = 118;
    periodicTable[117].atomicWeight = 294;
    strcpy(periodicTable[117].classification, "Noble Gas");
}

void displayMenu() {
    printf("\n=== Quantum Periodic Table Quiz ===\n");
    printf("1. Search for an Element\n");
    printf("2. Random Element Quiz\n");
    printf("0. Exit\n");
}

void searchElement() {
    char elementName[30];
    printf("Enter the name or symbol of the element: ");
    scanf("%s", elementName);

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        if (strcasecmp(periodicTable[i].name, elementName) == 0 || 
            strcasecmp(periodicTable[i].symbol, elementName) == 0) {
            displayElementDetails(periodicTable[i].atomicNumber);
            return;
        }
    }
    printf("Element not found!\n");
}

void displayElementDetails(int atomicNumber) {
    Element elem = periodicTable[atomicNumber - 1];
    printf("\nElement Details:\n");
    printf("Name: %s\n", elem.name);
    printf("Symbol: %s\n", elem.symbol);
    printf("Atomic Number: %d\n", elem.atomicNumber);
    printf("Atomic Weight: %.3f\n", elem.atomicWeight);
    printf("Classification: %s\n\n", elem.classification);
}

void randomQuiz() {
    int randomIndex = rand() % MAX_ELEMENTS;
    Element quizElement = periodicTable[randomIndex];
    
    char answer[10];
    printf("Quiz Time! What is the atomic symbol for %s? ", quizElement.name);
    scanf("%s", answer);

    if (strcasecmp(answer, quizElement.symbol) == 0) {
        printf("Correct! Well done, cosmic chemist!\n");
    } else {
        printf("Incorrect! The right answer is %s.\n", quizElement.symbol);
    }
}