//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define NUM_QUESTIONS 10

typedef struct {
    char symbol[3];
    char name[20];
    int atomicNumber;
} Element;

Element periodicTable[MAX_ELEMENTS] = {
    {"H", "Hydrogen", 1}, {"He", "Helium", 2}, {"Li", "Lithium", 3}, {"Be", "Beryllium", 4},
    {"B", "Boron", 5}, {"C", "Carbon", 6}, {"N", "Nitrogen", 7}, {"O", "Oxygen", 8},
    {"F", "Fluorine", 9}, {"Ne", "Neon", 10}, {"Na", "Sodium", 11}, {"Mg", "Magnesium", 12},
    {"Al", "Aluminum", 13}, {"Si", "Silicon", 14}, {"P", "Phosphorus", 15}, {"S", "Sulfur", 16},
    {"Cl", "Chlorine", 17}, {"Ar", "Argon", 18}, {"K", "Potassium", 19}, {"Ca", "Calcium", 20},
    // ... add more elements up to 118
};

void initializePeriodicTable() {
    // Initialize more elements
    // Elements from Atomic number 21 to 118 would be added here
}

void displayInstructions() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions about the elements of the periodic table.\n", NUM_QUESTIONS);
    printf("Try to guess the symbol or name based on the atomic number.\n");
    printf("Good luck!\n\n");
}

int randomQuestion() {
    return rand() % MAX_ELEMENTS;
}

void askQuestion() {
    int score = 0;
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        int index = randomQuestion();
        printf("Question %d: What is the symbol of the element with atomic number %d?\n", i + 1, periodicTable[index].atomicNumber);
    
        char answer[3];
        printf("Your answer: ");
        scanf("%2s", answer);
        
        if (strcasecmp(answer, periodicTable[index].symbol) == 0) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Wrong! The correct answer is %s.\n\n", periodicTable[index].symbol);
        }

        // To keep the quiz dynamic by rotating questions
    }
    
    printf("You scored %d out of %d.\n", score, NUM_QUESTIONS);
}

int main() {
    srand(time(NULL)); // Initialize random number generator
    initializePeriodicTable(); // Initialize the periodic table with all elements
    displayInstructions(); // Show the instructions
    askQuestion(); // Start asking questions

    return 0;
}