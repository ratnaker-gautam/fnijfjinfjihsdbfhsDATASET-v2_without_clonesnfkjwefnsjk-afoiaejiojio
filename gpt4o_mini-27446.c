//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 10
#define NAME_LENGTH 20
#define SYMBOL_LENGTH 3

typedef struct {
    char name[NAME_LENGTH];
    char symbol[SYMBOL_LENGTH];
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

void shuffleArray(Element arr[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void printQuizIntro() {
    printf("WELCOME TO THE SHOCKING PERIODIC TABLE QUIZ!\n");
    printf("Are you ready to be amazed and shocked?\n\n");
}

void askQuestion(Element element) {
    char answer[NAME_LENGTH];
    printf("What is the symbol for %s? ", element.name);
    scanf("%s", answer);

    if (strcmp(answer, element.symbol) == 0) {
        printf("WOW! Correct! You've got it! 🎉\n\n");
    } else {
        printf("OH NO! That's not right! The correct symbol is %s.\n\n", element.symbol);
    }
}

void runQuiz() {
    shuffleArray(periodicTable, MAX_ELEMENTS);
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        askQuestion(periodicTable[i]);
    }
}

int main() {
    printQuizIntro();
    runQuiz();
    printf("Thank you for participating! Remember, knowledge is power! 🔋\n");
    return 0;
}