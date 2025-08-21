//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[3];
    int atomicNumber;
    float atomicWeight;
    char category[MAX_NAME_LENGTH];
} Element;

Element periodicTable[MAX_ELEMENTS];

void initializePeriodicTable() {
    // Fill the periodic table with some example elements
    strcpy(periodicTable[0].name, "Hydrogen");
    strcpy(periodicTable[0].symbol, "H");
    periodicTable[0].atomicNumber = 1;
    periodicTable[0].atomicWeight = 1.008;
    strcpy(periodicTable[0].category, "Non-Metal");

    strcpy(periodicTable[1].name, "Helium");
    strcpy(periodicTable[1].symbol, "He");
    periodicTable[1].atomicNumber = 2;
    periodicTable[1].atomicWeight = 4.0026;
    strcpy(periodicTable[1].category, "Noble Gas");

    // Add more elements as needed...
    strcpy(periodicTable[2].name, "Lithium");
    strcpy(periodicTable[2].symbol, "Li");
    periodicTable[2].atomicNumber = 3;
    periodicTable[2].atomicWeight = 6.94;
    strcpy(periodicTable[2].category, "Alkali Metal");

    // More elements can be initialized here... 
}

void printElementDetails(const Element *element) {
    printf("Atomic Number: %d\n", element->atomicNumber);
    printf("Element: %s\n", element->name);
    printf("Symbol: %s\n", element->symbol);
    printf("Atomic Weight: %.2f\n", element->atomicWeight);
    printf("Category: %s\n", element->category);
    printf("----------------------\n");
}

void quizUser() {
    int score = 0;
    int totalQuestions = 3; // Set total quiz questions
    char answer[3];

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Answer the following questions:\n");

    // Question 1
    printf("1. What is the symbol for Oxygen? ");
    scanf("%s", answer);
    if (strcmp(answer, "O") == 0) {
        printf("Correct!\n");
        score++;
    } else {
        printf("Incorrect. The correct answer is O.\n");
    }
    
    // Question 2
    printf("2. What is the atomic number of Carbon? ");
    scanf("%s", answer);
    if (strcmp(answer, "6") == 0) {
        printf("Correct!\n");
        score++;
    } else {
        printf("Incorrect. The correct answer is 6.\n");
    }

    // Question 3
    printf("3. What is the category of Sodium? ");
    scanf("%s", answer);
    if (strcmp(answer, "Alkali Metal") == 0) {
        printf("Correct!\n");
        score++;
    } else {
        printf("Incorrect. The correct answer is Alkali Metal.\n");
    }

    // Final score
    printf("\nYou scored %d out of %d!\n", score, totalQuestions);
}

int main() {
    initializePeriodicTable();

    char choice;

    while (1) {
        printf("Periodic Table & Quiz Application\n");
        printf("1. Display an Element\n");
        printf("2. Take a Quiz\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf(" %c", &choice);

        switch (choice) {
        case '1': {
            int atomicNumber;
            printf("Enter atomic number (1 - 118): ");
            scanf("%d", &atomicNumber);
            if (atomicNumber >= 1 && atomicNumber <= MAX_ELEMENTS) {
                printElementDetails(&periodicTable[atomicNumber - 1]);
            } else {
                printf("Invalid atomic number!\n");
            }
            break;
        }
        case '2':
            quizUser();
            break;
        case '3':
            printf("Exiting the program. Goodbye!\n");
            exit(0);
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}