//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define BUFFER_SIZE 50

typedef struct {
    char symbol[3];
    char name[20];
    int atomicNumber;
    double atomicWeight;
} Element;

// Initialize the periodic table with elements
void initializePeriodicTable(Element table[]) {
    strcpy(table[0].symbol, "H");
    strcpy(table[0].name, "Hydrogen");
    table[0].atomicNumber = 1;
    table[0].atomicWeight = 1.008;

    strcpy(table[1].symbol, "He");
    strcpy(table[1].name, "Helium");
    table[1].atomicNumber = 2;
    table[1].atomicWeight = 4.0026;

    strcpy(table[2].symbol, "Li");
    strcpy(table[2].name, "Lithium");
    table[2].atomicNumber = 3;
    table[2].atomicWeight = 6.94;
    
    // Continue adding elements up to 118...
    // For demonstration, we'll only include a few
    // Could stub or add a few more...
    
    strcpy(table[3].symbol, "Be");
    strcpy(table[3].name, "Beryllium");
    table[3].atomicNumber = 4;
    table[3].atomicWeight = 9.0122;

    // Add more additional elements up to the maximum of 118 here...
}

// Function for asking quiz questions
void quiz(Element table[]) {
    int score = 0;
    int totalQuestions = 5;
    
    // Shuffle questions
    srand(time(NULL));
    
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions. Answer them correctly to score points!\n", totalQuestions);
    printf("Let's start!\n\n");

    for (int i = 0; i < totalQuestions; i++) {
        int randomIndex = rand() % MAX_ELEMENTS; // Randomize index from periodic table
        printf("Question %d: What is the atomic symbol for %s?\n", i + 1, table[randomIndex].name);
        
        char answer[3];
        printf("Your answer: ");
        fgets(answer, BUFFER_SIZE, stdin);
        
        // Remove newline character
        answer[strcspn(answer, "\n")] = 0;

        if (strcmp(answer, table[randomIndex].symbol) == 0) {
            printf("Correct! You've earned a point.\n\n");
            score++;
        } else {
            printf("Incorrect! The correct answer is %s.\n\n", table[randomIndex].symbol);
        }
    }

    printf("Quiz over! Your total score is: %d out of %d.\n", score, totalQuestions);
}

// Main function
int main() {
    Element periodicTable[MAX_ELEMENTS] = {0};
    
    initializePeriodicTable(periodicTable);

    // Call the quiz function
    quiz(periodicTable);

    printf("Thank you for playing the Periodic Table Quiz! Keep exploring chemistry!\n");
    
    return 0;
}