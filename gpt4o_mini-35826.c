//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: peaceful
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
    char category[MAX_NAME_LENGTH];
} Element;

Element periodicTable[MAX_ELEMENTS] = {
    {1, "Hydrogen", "H", 1.008, "Nonmetal"},
    {2, "Helium", "He", 4.0026, "Noble gas"},
    {3, "Lithium", "Li", 6.94, "Alkali metal"},
    {4, "Beryllium", "Be", 9.0122, "Alkaline earth metal"},
    {5, "Boron", "B", 10.81, "Metalloid"},
    {6, "Carbon", "C", 12.011, "Nonmetal"},
    {7, "Nitrogen", "N", 14.007, "Nonmetal"},
    {8, "Oxygen", "O", 15.999, "Nonmetal"},
    {9, "Fluorine", "F", 18.998, "Nonmetal"},
    {10, "Neon", "Ne", 20.180, "Noble gas"},
    // Add more elements as needed...
    {118, "Oganesson", "Og", 294, "Noble gas"}
};

void displayIntro() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Test your knowledge about the elements in the periodic table.\n");
    printf("You will be asked a series of questions based on the periodic table.\n");
    printf("Let's begin...\n\n");
}

void askQuestion(int questionNumber) {
    Element element = periodicTable[questionNumber - 1];
    printf("Question %d: What is the atomic symbol of %s?\n", questionNumber, element.name);
}

char getUserInput() {
    char input[3];
    printf("Your answer: ");
    fgets(input, sizeof(input), stdin);
    return input[0];
}

void checkAnswer(int questionNumber, char userAnswer) {
    Element element = periodicTable[questionNumber - 1];
    if (toupper(userAnswer) == toupper(element.symbol[0])) {
        printf("Correct! The symbol for %s is %s.\n\n", element.name, element.symbol);
    } else {
        printf("Wrong! The correct symbol is %s.\n\n", element.symbol);
    }
}

int main() {
    int totalQuestions = MAX_ELEMENTS;
    int score = 0;

    displayIntro();

    for (int i = 1; i <= totalQuestions; i++) {
        askQuestion(i);
        char userAnswer = getUserInput();
        checkAnswer(i, userAnswer);
    }

    printf("Quiz completed! You answered %d out of %d questions correctly.\n", score, totalQuestions);
    printf("Thank you for playing!\n");

    return 0;
}