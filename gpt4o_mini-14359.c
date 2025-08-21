//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char symbol[3];
    char name[MAX_NAME_LENGTH];
    int atomicNumber;
} Element;

Element periodicTable[] = {
    {"H", "Hydrogen", 1},
    {"He", "Helium", 2},
    {"Li", "Lithium", 3},
    {"Be", "Beryllium", 4},
    {"B", "Boron", 5},
    {"C", "Carbon", 6},
    {"N", "Nitrogen", 7},
    {"O", "Oxygen", 8},
    {"F", "Fluorine", 9},
    {"Ne", "Neon", 10}
};

void displayInstructions() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked to guess the name of the element given its symbol.\n");
    printf("You have %d attempts to guess the correct elements.\n\n", MAX_ELEMENTS);
}

void shuffleElements(Element* elements, int count) {
    srand(time(NULL));
    for (int i = 0; i < count; i++) {
        int j = rand() % count;
        Element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

int askQuestion(Element element) {
    char userAnswer[MAX_NAME_LENGTH];
    printf("What is the name of the element with the symbol '%s'? ", element.symbol);
    fgets(userAnswer, MAX_NAME_LENGTH, stdin);
    userAnswer[strcspn(userAnswer, "\n")] = 0;  // Remove new line character

    if (strcasecmp(userAnswer, element.name) == 0) {
        printf("Correct!\n");
        return 1;
    } else {
        printf("Incorrect. The correct answer is %s.\n", element.name);
        return 0;
    }
}

int main() {
    displayInstructions();

    int score = 0;

    // Shuffle elements for randomness
    shuffleElements(periodicTable, MAX_ELEMENTS);

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        score += askQuestion(periodicTable[i]);
    }

    printf("\nQuiz finished! Your total score is: %d out of %d\n", score, MAX_ELEMENTS);
    printf("Thank you for participating!\n");

    return 0;
}