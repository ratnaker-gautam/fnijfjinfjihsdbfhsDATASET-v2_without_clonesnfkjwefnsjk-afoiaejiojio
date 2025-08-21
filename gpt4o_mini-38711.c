//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define NAME_LENGTH 20
#define SYMBOL_LENGTH 3

typedef struct {
    char name[NAME_LENGTH];
    char symbol[SYMBOL_LENGTH];
    int atomicNumber;
} Element;

Element periodicTable[MAX_ELEMENTS];

// Function to initialize the periodic table
void initializePeriodicTable() {
    // Sample elements. In a real program, you might load these from a file or database.
    strncpy(periodicTable[0].name, "Hydrogen", NAME_LENGTH);
    strncpy(periodicTable[0].symbol, "H", SYMBOL_LENGTH);
    periodicTable[0].atomicNumber = 1;

    strncpy(periodicTable[1].name, "Helium", NAME_LENGTH);
    strncpy(periodicTable[1].symbol, "He", SYMBOL_LENGTH);
    periodicTable[1].atomicNumber = 2;

    strncpy(periodicTable[2].name, "Lithium", NAME_LENGTH);
    strncpy(periodicTable[2].symbol, "Li", SYMBOL_LENGTH);
    periodicTable[2].atomicNumber = 3;

    strncpy(periodicTable[3].name, "Beryllium", NAME_LENGTH);
    strncpy(periodicTable[3].symbol, "Be", SYMBOL_LENGTH);
    periodicTable[3].atomicNumber = 4;

    // Add more elements as needed
}

// Function to get a random element for the quiz
Element getRandomElement() {
    srand(time(0));
    int randomIndex = rand() % 4; // Adjust range according to initialized elements
    return periodicTable[randomIndex];
}

// Function to conduct the quiz
void conductQuiz() {
    Element element = getRandomElement();
    
    printf("What is the symbol for %s (Atomic Number: %d)? ", element.name, element.atomicNumber);
    
    char answer[SYMBOL_LENGTH];
    scanf("%s", answer);
    
    if (strcmp(answer, element.symbol) == 0) {
        printf("Correct! Well done.\n");
    } else {
        printf("Incorrect! The correct symbol is %s.\n", element.symbol);
    }
}

// Function to display the periodic table
void displayPeriodicTable() {
    printf("Period Table:\n");
    printf("-----------------------------------------------------------\n");
    printf("| Atomic Number | Name       | Symbol |\n");
    printf("-----------------------------------------------------------\n");
    
    for (int i = 0; i < 4; i++) {
        printf("| %5d        | %-10s | %-5s |\n", 
               periodicTable[i].atomicNumber, 
               periodicTable[i].name, 
               periodicTable[i].symbol);
    }

    printf("-----------------------------------------------------------\n");
}

// Main function
int main() {
    int choice;
    
    // Initialize the periodic table
    initializePeriodicTable();
    
    while (1) {
        printf("\nWelcome to the Periodic Table Quiz!\n");
        printf("1. Take the quiz\n");
        printf("2. Display the periodic table\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                conductQuiz();
                break;
            case 2:
                displayPeriodicTable();
                break;
            case 3:
                printf("Exiting the quiz. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}