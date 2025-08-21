//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 10
#define QUESTION_LENGTH 100
#define ANSWER_LENGTH 3

typedef struct {
    char name[20];
    char symbol[3];
    int atomicNumber;
} Element;

Element periodicTable[MAX_ELEMENTS] = {
    {"Hydrogen", "H", 1}, {"Helium", "He", 2},
    {"Lithium", "Li", 3}, {"Beryllium", "Be", 4},
    {"Boron", "B", 5}, {"Carbon", "C", 6},
    {"Nitrogen", "N", 7}, {"Oxygen", "O", 8},
    {"Fluorine", "F", 9}, {"Neon", "Ne", 10}
};

void printWelcomeMessage() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Test your knowledge of elements and their symbols!\n\n");
}

void askQuestions() {
    int score = 0;
    int askedIndices[MAX_ELEMENTS] = {0};
    int askedCount = 0;
    
    srand(time(NULL));

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        int index;
        do {
            index = rand() % MAX_ELEMENTS;
        } while(askedIndices[index] == 1);
        
        askedIndices[index] = 1;
        askedCount++;
        
        printf("What is the symbol for %s? ", periodicTable[index].name);
        char answer[ANSWER_LENGTH];
        fgets(answer, ANSWER_LENGTH, stdin);
        answer[strcspn(answer, "\n")] = 0; // Remove newline

        if (strcmp(answer, periodicTable[index].symbol) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct symbol is %s.\n", periodicTable[index].symbol);
        }

        if (askedCount >= MAX_ELEMENTS) {
            break; // All questions have been asked
        }
        
        printf("\n");
    }
    
    printf("Your final score is: %d out of %d\n", score, MAX_ELEMENTS);
}

int main() {
    printWelcomeMessage();
    askQuestions();
    
    printf("Thank you for playing! Goodbye!\n");
    return 0;
}