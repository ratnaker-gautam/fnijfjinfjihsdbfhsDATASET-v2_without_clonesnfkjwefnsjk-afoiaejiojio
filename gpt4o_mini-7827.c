//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 20

typedef struct {
    int atomicNumber;
    char name[MAX_NAME_LENGTH];
    char symbol[3];
    float atomicWeight;
} Element;

Element periodicTable[MAX_ELEMENTS] = {
    {1, "Hydrogen", "H", 1.008},
    {2, "Helium", "He", 4.0026},
    {3, "Lithium", "Li", 6.94},
    {4, "Beryllium", "Be", 9.0122},
    {5, "Boron", "B", 10.81},
    {6, "Carbon", "C", 12.011},
    {7, "Nitrogen", "N", 14.007},
    {8, "Oxygen", "O", 15.999},
    {9, "Fluorine", "F", 18.998},
    {10, "Neon", "Ne", 20.180},
    // Add more elements as needed
    {11, "Sodium", "Na", 22.990},
    {12, "Magnesium", "Mg", 24.305},
    {13, "Aluminum", "Al", 26.982},
    {14, "Silicon", "Si", 28.085},
    {15, "Phosphorus", "P", 30.974},
    {16, "Sulfur", "S", 32.06},
    {17, "Chlorine", "Cl", 35.45},
    {18, "Argon", "Ar", 39.948},
    // Keep filling in the rest...
};

void displayInstructions() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked questions about various elements.\n");
    printf("Enter the answer as either the symbol or the name of the element.\n");
    printf("Type 'exit' to quit the quiz.\n");
    printf("Let's get started!\n\n");
}

void askQuestion(int index) {
    printf("What is the symbol for the element %s? ", periodicTable[index].name);
}

int checkAnswer(int index, const char* answer) {
    return (strcasecmp(answer, periodicTable[index].symbol) == 0 ||
            strcasecmp(answer, periodicTable[index].name) == 0);
}

int main() {
    char answer[50];
    int score = 0;
    int totalQuestions = sizeof(periodicTable) / sizeof(periodicTable[0]);

    displayInstructions();

    for (int i = 0; i < totalQuestions; i++) {
        askQuestion(i);
        printf("Your answer: ");
        fgets(answer, sizeof(answer), stdin);
        answer[strcspn(answer, "\n")] = 0; // Strip newline character

        if (strcasecmp(answer, "exit") == 0) {
            break;
        }

        if (checkAnswer(i, answer)) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was %s (%s).\n", periodicTable[i].name, periodicTable[i].symbol);
        }

        printf("Your current score: %d/%d\n\n", score, i + 1);
    }

    printf("Quiz finished! Your final score is: %d/%d\n", score, totalQuestions);
    return 0;
}