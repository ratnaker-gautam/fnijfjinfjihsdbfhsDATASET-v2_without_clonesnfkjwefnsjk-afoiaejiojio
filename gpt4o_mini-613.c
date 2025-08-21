//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 30
#define MAX_SYMBOL_LENGTH 3

typedef struct {
    int atomicNumber;
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    double atomicWeight;
} Element;

void initializeElements(Element elements[]);
void quizUser(Element elements[]);
int getRandomQuestionType();
void askQuestion(Element elements[], int type);

int main() {
    Element elements[MAX_ELEMENTS];
    initializeElements(elements);
    
    printf("Welcome to the Periodic Table Quiz!\n");
    quizUser(elements);
    
    printf("Thank you for playing!\n");
    return 0;
}

void initializeElements(Element elements[]) {
    // Example initialization for some elements
    elements[0] = (Element){1, "Hydrogen", "H", 1.008};
    elements[1] = (Element){2, "Helium", "He", 4.0026};
    elements[2] = (Element){6, "Carbon", "C", 12.011};
    elements[3] = (Element){8, "Oxygen", "O", 15.999};
    elements[4] = (Element){26, "Iron", "Fe", 55.845};
    // Additional elements can be added here...
    for (int i = 5; i < MAX_ELEMENTS; i++) {
        elements[i].atomicNumber = 0; // Uninitialized
    }
}

void quizUser(Element elements[]) {
    char playAgain;
    do {
        int questionType = getRandomQuestionType();
        askQuestion(elements, questionType);
        
        printf("Would you like to play again? (y/n): ");
        scanf(" %c", &playAgain);
    } while (playAgain == 'y' || playAgain == 'Y');
}

int getRandomQuestionType() {
    return rand() % 3; // Generates a number between 0 and 2
}

void askQuestion(Element elements[], int type) {
    int targetElementIndex = rand() % MAX_ELEMENTS;
    
    // Ensure we have a valid element
    while (elements[targetElementIndex].atomicNumber == 0) {
        targetElementIndex = rand() % MAX_ELEMENTS;
    }
    
    Element targetElement = elements[targetElementIndex];
    char answer[MAX_NAME_LENGTH];
    
    switch(type) {
        case 0: // Ask for symbol
            printf("What is the symbol for %s? ", targetElement.name);
            scanf("%s", answer);
            if (strcmp(answer, targetElement.symbol) == 0) {
                printf("Correct!\n");
            } else {
                printf("Incorrect! The correct answer is %s.\n", targetElement.symbol);
            }
            break;
        case 1: // Ask for name
            printf("What is the name of element with symbol %s? ", targetElement.symbol);
            scanf("%s", answer);
            if (strcmp(answer, targetElement.name) == 0) {
                printf("Correct!\n");
            } else {
                printf("Incorrect! The correct answer is %s.\n", targetElement.name);
            }
            break;
        case 2: // Ask for atomic number
            printf("What is the atomic number of %s? ", targetElement.name);
            int userAnswer;
            scanf("%d", &userAnswer);
            if (userAnswer == targetElement.atomicNumber) {
                printf("Correct!\n");
            } else {
                printf("Incorrect! The correct answer is %d.\n", targetElement.atomicNumber);
            }
            break;
    }
}