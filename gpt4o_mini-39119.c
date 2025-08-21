//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 10

typedef struct {
    char name[20];
    char symbol[3];
    int atomicNumber;
} Element;

Element periodicTable[MAX_ELEMENTS] = {
    {"Hydrogen", "H", 1},
    {"Helium", "He", 2},
    {"Lithium", "Li", 3},
    {"Beryllium", "Be", 4},
    {"Boron", "B", 5},
    {"Carbon", "C", 6},
    {"Nitrogen", "N", 7},
    {"Oxygen", "O", 8},
    {"Fluorine", "F", 9},
    {"Neon", "Ne", 10}
};

void displayInstructions() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked about the names, symbols, and atomic numbers of some elements.\n");
    printf("Answer the questions as accurately as you can.\n");
    printf("Type 'exit' at any time to end the quiz.\n\n");
}

int askQuestion(int index) {
    char answer[20];
    int score = 0;

    printf("Question %d: What is the symbol of %s? ", index + 1, periodicTable[index].name);
    scanf("%s", answer);
    
    // Check for exit condition
    if (strcmp(answer, "exit") == 0) {
        printf("You have chosen to exit the quiz. Thank you!\n");
        exit(0);
    }
    
    if (strcmp(answer, periodicTable[index].symbol) == 0) {
        printf("Correct!\n");
        score = 1; // One point for a correct answer
    } else {
        printf("Incorrect! The correct answer is: %s\n", periodicTable[index].symbol);
    }
    
    return score;
}

int askAtomicNumberQuestion(int index) {
    char answer[5];
    int score = 0;

    printf("Question %d: What is the atomic number of %s? ", index + 1, periodicTable[index].name);
    scanf("%s", answer);
    
    // Convert string to integer
    int atomicNumberAnswer = atoi(answer);
    
    // Check for exit condition
    if (strcmp(answer, "exit") == 0) {
        printf("You have chosen to exit the quiz. Thank you!\n");
        exit(0);
    }

    if (atomicNumberAnswer == periodicTable[index].atomicNumber) {
        printf("Correct!\n");
        score = 1; // One point for a correct answer
    } else {
        printf("Incorrect! The correct atomic number is: %d\n", periodicTable[index].atomicNumber);
    }
    
    return score;
}

void startQuiz() {
    int totalScore = 0;

    // Shuffle questions to make it more interesting
    srand(time(NULL));
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        int j = rand() % MAX_ELEMENTS;
        // Swap elements
        Element temp = periodicTable[i];
        periodicTable[i] = periodicTable[j];
        periodicTable[j] = temp;
    }

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        totalScore += askQuestion(i);
        totalScore += askAtomicNumberQuestion(i);
    }

    printf("\nYour total score is: %d out of %d\n", totalScore, MAX_ELEMENTS * 2);
}

int main() {
    displayInstructions();
    startQuiz();
    return 0;
}