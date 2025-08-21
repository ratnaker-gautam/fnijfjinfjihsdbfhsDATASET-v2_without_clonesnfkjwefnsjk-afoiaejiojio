//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 10
#define MAX_QUIZ_QUESTIONS 5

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

void shuffleElements(Element *elements, int count) {
    srand(time(NULL));
    for (int i = count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

void askQuestion(Element element, int *score) {
    char answer[20];

    printf("\nWhat is the chemical symbol for %s? ", element.name);
    scanf("%s", answer);

    if (strcmp(answer, element.symbol) == 0) {
        printf("Correct! 🎉\n");
        (*score)++;
    } else {
        printf("Oops! The correct answer is %s.\n", element.symbol);
    }
}

void printResult(int score) {
    printf("\nQuiz completed! 📊\n");
    printf("Your score: %d out of %d\n", score, MAX_QUIZ_QUESTIONS);
    if (score == MAX_QUIZ_QUESTIONS) {
        printf("Amazing! You're a chemistry wizard! 🧙‍♂️✨\n");
    } else if (score >= MAX_QUIZ_QUESTIONS / 2) {
        printf("Good job! You have a solid understanding! 👍\n");
    } else {
        printf("Keep practicing! You can do it! 💪\n");
    }
}

int main() {
    printf("Welcome to the Periodic Table Quiz! 🎉\n");
    printf("Let's see how much you know about the elements! 🚀\n");

    int score = 0;

    // Shuffle the elements
    shuffleElements(periodicTable, MAX_ELEMENTS);

    for (int i = 0; i < MAX_QUIZ_QUESTIONS; i++) {
        askQuestion(periodicTable[i], &score);
    }

    printResult(score);

    printf("\nThank you for playing! Come back anytime for another round! 🎊\n");
    return 0;
}