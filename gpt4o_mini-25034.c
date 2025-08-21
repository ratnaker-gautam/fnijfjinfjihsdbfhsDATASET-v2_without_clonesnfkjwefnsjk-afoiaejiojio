//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOTAL_ELEMENTS 118
#define MAX_NAME_LENGTH 20

typedef struct {
    char symbol[3];
    char name[MAX_NAME_LENGTH];
    int atomicNumber;
} Element;

Element periodicTable[TOTAL_ELEMENTS] = {
    {"H", "Hydrogen", 1},
    {"He", "Helium", 2},
    {"Li", "Lithium", 3},
    {"Be", "Beryllium", 4},
    {"B", "Boron", 5},
    // Add all elements up to 118 for completeness
    // For brevity, some elements are omitted here...
    {"Og", "Oganesson", 118}
};

void startQuiz();
void displayElement(Element element);
int askQuestion(int index);
void shuffleElements(int *arr, int n);
void printScore(int score);

int main() {
    srand(time(0)); // Seed for random number generation
    startQuiz();
    return 0;
}

void startQuiz() {
    int score = 0;
    int numQuestions = 10;
    int indices[TOTAL_ELEMENTS];

    // Generate a list of indices to question
    for (int i = 0; i < TOTAL_ELEMENTS; i++) {
        indices[i] = i;
    }

    shuffleElements(indices, TOTAL_ELEMENTS);

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions.\n", numQuestions);
    printf("Type your answer (symbol or full name) and press enter.\n");
    printf("Let's begin!\n\n");

    for (int i = 0; i < numQuestions; i++) {
        int elementIndex = indices[i % TOTAL_ELEMENTS];
        score += askQuestion(elementIndex);
    }

    printScore(score);
}

void displayElement(Element element) {
    printf("Element: %s (%s), Atomic Number: %d\n", element.name, element.symbol, element.atomicNumber);
}

int askQuestion(int index) {
    char answer[MAX_NAME_LENGTH];
    int correctAnswer = 0;

    // Ask for the correct symbol
    printf("What is the symbol for %s? ", periodicTable[index].name);
    fgets(answer, sizeof(answer), stdin);
    answer[strcspn(answer, "\n")] = '\0'; // Remove newline character

    if (strcmp(answer, periodicTable[index].symbol) == 0) {
        printf("Correct!\n\n");
        return 1; // Correct answer
    } else {
        printf("Incorrect! The correct symbol is %s.\n\n", periodicTable[index].symbol);
        return 0; // Incorrect answer
    }
}

void shuffleElements(int *arr, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        // Swap elements
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void printScore(int score) {
    printf("Quiz finished!\n");
    printf("Your score: %d out of 10\n", score);
    if (score >= 8) {
        printf("Great job! You're a periodic table master!\n");
    } else if (score >= 5) {
        printf("Not bad! Keep studying the periodic table!\n");
    } else {
        printf("Looks like you need more practice. Review the periodic table to improve!\n");
    }
}