//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118

typedef struct {
    char symbol[3];
    char name[20];
    int atomicNumber;
    float atomicWeight;
} Element;

Element periodicTable[MAX_ELEMENTS];

void initializeDatabase() {
    // Initialize the periodic table with sample data
    strncpy(periodicTable[0].name, "Hydrogen", sizeof(periodicTable[0].name));
    strncpy(periodicTable[0].symbol, "H", sizeof(periodicTable[0].symbol));
    periodicTable[0].atomicNumber = 1;
    periodicTable[0].atomicWeight = 1.008;

    strncpy(periodicTable[1].name, "Helium", sizeof(periodicTable[1].name));
    strncpy(periodicTable[1].symbol, "He", sizeof(periodicTable[1].symbol));
    periodicTable[1].atomicNumber = 2;
    periodicTable[1].atomicWeight = 4.0026;

    // Add more elements as needed...
    // For simplicity, let's fill in just a few more
    strncpy(periodicTable[2].name, "Lithium", sizeof(periodicTable[2].name));
    strncpy(periodicTable[2].symbol, "Li", sizeof(periodicTable[2].symbol));
    periodicTable[2].atomicNumber = 3;
    periodicTable[2].atomicWeight = 6.94;

    strncpy(periodicTable[3].name, "Beryllium", sizeof(periodicTable[3].name));
    strncpy(periodicTable[3].symbol, "Be", sizeof(periodicTable[3].symbol));
    periodicTable[3].atomicNumber = 4;
    periodicTable[3].atomicWeight = 9.0122;

    strcpy(periodicTable[4].name, "Boron");
    strcpy(periodicTable[4].symbol, "B");
    periodicTable[4].atomicNumber = 5;
    periodicTable[4].atomicWeight = 10.81;

    // Continue populating the periodic table...
    // For brevity, let's assume the initial table is populated.
}

void getRandomElement(int *index) {
    *index = rand() % 5;  // Generate a random index from 0 to 4 (only first 5 elements)
}

void quizUser() {
    int index;
    getRandomElement(&index);

    printf("Guess the element with atomic number %d:\n", periodicTable[index].atomicNumber);
    
    char userAnswer[20];
    printf("Enter the full name of the element: ");
    fgets(userAnswer, sizeof(userAnswer), stdin);
    userAnswer[strcspn(userAnswer, "\n")] = '\0'; // Remove newline character

    if (strcasecmp(userAnswer, periodicTable[index].name) == 0) {
        printf("Correct! %s is indeed the element with atomic number %d.\n", periodicTable[index].name, periodicTable[index].atomicNumber);
    } else {
        printf("Incorrect! The correct answer is %s.\n", periodicTable[index].name);
    }
}

void printMenu() {
    printf("\n--- Periodic Table Quiz ---\n");
    printf("1. Start Quiz\n");
    printf("2. Exit\n");
}

int main() {
    srand(time(NULL));
    initializeDatabase();

    while (1) {
        printMenu();
        
        int choice;
        printf("Enter your choice: ");
        scanf("%d", &choice);
        while(getchar() != '\n');  // Clear input buffer
        
        if (choice == 1) {
            quizUser();
        } else if (choice == 2) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}