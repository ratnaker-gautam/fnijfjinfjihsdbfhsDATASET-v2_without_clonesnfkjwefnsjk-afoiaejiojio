//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_LEN 100

typedef struct {
    char name[MAX_LEN];
    char symbol[3];
    int atomicNumber;
} Element;

Element periodicTable[MAX_ELEMENTS] = {
    {"Hydrogen", "H", 1}, {"Helium", "He", 2}, {"Lithium", "Li", 3}, {"Beryllium", "Be", 4},
    {"Boron", "B", 5}, {"Carbon", "C", 6}, {"Nitrogen", "N", 7}, {"Oxygen", "O", 8},
    {"Fluorine", "F", 9}, {"Neon", "Ne", 10}, {"Sodium", "Na", 11}, {"Magnesium", "Mg", 12},
    {"Aluminum", "Al", 13}, {"Silicon", "Si", 14}, {"Phosphorus", "P", 15}, {"Sulfur", "S", 16},
    {"Chlorine", "Cl", 17}, {"Argon", "Ar", 18}, {"Potassium", "K", 19}, {"Calcium", "Ca", 20},
    // Add more elements for a complete periodic table...
};

void showWelcomeMessage() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Test your knowledge of element names and symbols.\n");
    printf("You will get 5 random questions. Answer them correctly!\n\n");
}

int getRandomQuestion(int max) {
    return rand() % max;
}

void askQuestion(Element element) {
    char answer[MAX_LEN];
    printf("What is the symbol for %s? ", element.name);
    fgets(answer, MAX_LEN, stdin);
    answer[strcspn(answer, "\n")] = 0; // Remove the newline character

    if (strcmp(answer, element.symbol) == 0) {
        printf("Correct!\n\n");
    } else {
        printf("Wrong! The correct answer is: %s\n\n", element.symbol);
    }
}

void startQuiz() {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        int questionIndex = getRandomQuestion(MAX_ELEMENTS);
        askQuestion(periodicTable[questionIndex]);
    }

    printf("Quiz over! Thank you for participating.\n");
}

int main() {
    showWelcomeMessage();
    startQuiz();
    return 0;
}