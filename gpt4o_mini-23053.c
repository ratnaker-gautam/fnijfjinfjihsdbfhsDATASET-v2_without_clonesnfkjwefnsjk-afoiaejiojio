//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ELEMENTS_COUNT 10
#define MAX_QUESTION 5

typedef struct {
    char name[20];
    char symbol[3];
    int atomicNumber;
} Element;

void initializeElements(Element elements[]);
void shuffleElements(Element elements[], int size);
void askQuestion(const Element *element);
void displayScore(int correctAnswers, int totalQuestions);

int main() {
    Element elements[ELEMENTS_COUNT];
    int correctAnswers = 0;

    // Initialize the elements array
    initializeElements(elements);

    // Shuffle the elements to randomize the questions
    shuffleElements(elements, ELEMENTS_COUNT);

    printf("Welcome to the Periodic Table Quiz! You will answer %d questions.\n\n", MAX_QUESTION);

    // Ask the questions for MAX_QUESTION times
    for (int i = 0; i < MAX_QUESTION; i++) {
        askQuestion(&elements[i]);
        printf("\n");
    }

    // Display the final score
    displayScore(correctAnswers, MAX_QUESTION);

    return 0;
}

void initializeElements(Element elements[]) {
    // Fill the elements array with some basic elements
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    elements[0].atomicNumber = 1;

    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    elements[1].atomicNumber = 2;

    strcpy(elements[2].name, "Lithium");
    strcpy(elements[2].symbol, "Li");
    elements[2].atomicNumber = 3;

    strcpy(elements[3].name, "Beryllium");
    strcpy(elements[3].symbol, "Be");
    elements[3].atomicNumber = 4;

    strcpy(elements[4].name, "Boron");
    strcpy(elements[4].symbol, "B");
    elements[4].atomicNumber = 5;

    strcpy(elements[5].name, "Carbon");
    strcpy(elements[5].symbol, "C");
    elements[5].atomicNumber = 6;

    strcpy(elements[6].name, "Nitrogen");
    strcpy(elements[6].symbol, "N");
    elements[6].atomicNumber = 7;

    strcpy(elements[7].name, "Oxygen");
    strcpy(elements[7].symbol, "O");
    elements[7].atomicNumber = 8;

    strcpy(elements[8].name, "Fluorine");
    strcpy(elements[8].symbol, "F");
    elements[8].atomicNumber = 9;

    strcpy(elements[9].name, "Neon");
    strcpy(elements[9].symbol, "Ne");
    elements[9].atomicNumber = 10;
}

void shuffleElements(Element elements[], int size) {
    srand(time(0)); // Seed the random number generator
    for (int i = 0; i < size; i++) {
        int j = rand() % size;
        Element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

void askQuestion(const Element *element) {
    char answer[3];
    printf("What is the symbol of the element with atomic number %d?\n", element->atomicNumber);
    scanf("%s", answer);

    // Convert answer to uppercase for case-insensitivity
    for (int i = 0; answer[i]; i++) {
        answer[i] = toupper(answer[i]);
    }

    if (strcmp(answer, element->symbol) == 0) {
        printf("Correct!\n");
    } else {
        printf("Wrong! The correct answer is %s.\n", element->symbol);
    }
}

void displayScore(int correctAnswers, int totalQuestions) {
    printf("\nYou answered %d out of %d questions correctly.\n", correctAnswers, totalQuestions);
    float percentage = ((float)correctAnswers / totalQuestions) * 100;
    printf("Your score: %.2f%%\n", percentage);
}