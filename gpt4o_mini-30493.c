//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 10

typedef struct {
    char name[30];
    char symbol[3];
    int atomicNumber;
} Element;

Element periodicTable[] = {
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
    printf("You will be asked questions about the elements.\n");
    printf("Type your answer and press Enter.\n\n");
}

void generateQuestions(int indices[], int size) {
    srand(time(NULL));
    for(int i = 0; i < size; i++) {
        indices[i] = rand() % (sizeof(periodicTable) / sizeof(periodicTable[0]));
    }
}

void askQuestions(int indices[], int size) {
    char answer[3];
    int score = 0;

    for(int i = 0; i < size; i++) {
        printf("What is the symbol of %s? ", periodicTable[indices[i]].name);
        fgets(answer, sizeof(answer), stdin);
        answer[strcspn(answer, "\n")] = '\0'; // Remove the newline character

        if(strcmp(answer, periodicTable[indices[i]].symbol) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct symbol is %s.\n", periodicTable[indices[i]].symbol);
        }
    }

    printf("Your score: %d out of %d\n", score, size);
}

void showScorePercentage(int score, int total) {
    float percentage = ((float)score / total) * 100;
    printf("You scored %.2f%%.\n", percentage);
}

int main() {
    int questionsCount = 5;
    int indices[MAX_ELEMENTS];

    displayInstructions();
    generateQuestions(indices, questionsCount);
    askQuestions(indices, questionsCount);

    return 0;
}