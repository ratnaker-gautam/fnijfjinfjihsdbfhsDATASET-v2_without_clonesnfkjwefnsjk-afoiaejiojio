//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: grateful
#include <stdio.h>
#include <string.h>

#define MAX_ELEMENTS 10

typedef struct {
    char symbol[3];
    char name[50];
    int atomicNumber;
} Element;

void displayElementInfo(Element e) {
    printf("\nElement Information:\n");
    printf("Name: %s\n", e.name);
    printf("Symbol: %s\n", e.symbol);
    printf("Atomic Number: %d\n", e.atomicNumber);
}

void initializeElements(Element elements[MAX_ELEMENTS]) {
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

int quizUser(Element elements[MAX_ELEMENTS]) {
    int score = 0;
    char answer[50];

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        printf("\nQuestion %d:\nWhat is the name of the element with the symbol '%s'? ", i + 1, elements[i].symbol);
        fgets(answer, sizeof(answer), stdin);
        // Remove trailing newline character
        answer[strcspn(answer, "\n")] = 0;

        if (strcasecmp(answer, elements[i].name) == 0) {
            printf("Correct! Well done!\n");
            score++;
        } else {
            printf("Oops! The correct answer is: %s\n", elements[i].name);
            displayElementInfo(elements[i]);
        }
    }
    
    return score;
}

void displayScore(int score) {
    printf("\nYour total score is: %d out of %d.\n", score, MAX_ELEMENTS);
    if (score == MAX_ELEMENTS) {
        printf("Congratulations! You are a Periodic Table Master!\n");
    } else if (score >= MAX_ELEMENTS / 2) {
        printf("Good job! You have a solid understanding of the elements!\n");
    } else {
        printf("Don't worry! Keep studying and you'll improve!\n");
    }
}

int main() {
    Element elements[MAX_ELEMENTS];
    int score;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Let's see how well you know your elements!\n");
    
    initializeElements(elements);
    
    score = quizUser(elements);
    
    displayScore(score);

    printf("\nThank you for participating! Keep exploring the wonders of Chemistry!\n");
    
    return 0;
}