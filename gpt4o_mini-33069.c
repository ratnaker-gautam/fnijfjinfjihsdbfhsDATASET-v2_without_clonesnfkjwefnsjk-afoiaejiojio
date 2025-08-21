//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_LEN 100

typedef struct {
    char name[MAX_LEN];
    char symbol[MAX_LEN];
    int atomicNumber;
    char usage[MAX_LEN];
} Element;

void initializeElements(Element elements[]) {
    // Initialize a small set of elements for the quiz
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    elements[0].atomicNumber = 1;
    strcpy(elements[0].usage, "Used in water and as a fuel source.");

    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    elements[1].atomicNumber = 2;
    strcpy(elements[1].usage, "Used in balloons and as a cooling medium.");

    strcpy(elements[2].name, "Lithium");
    strcpy(elements[2].symbol, "Li");
    elements[2].atomicNumber = 3;
    strcpy(elements[2].usage, "Used in batteries.");

    strcpy(elements[3].name, "Carbon");
    strcpy(elements[3].symbol, "C");
    elements[3].atomicNumber = 6;
    strcpy(elements[3].usage, "Found in all organic life.");

    strcpy(elements[4].name, "Oxygen");
    strcpy(elements[4].symbol, "O");
    elements[4].atomicNumber = 8;
    strcpy(elements[4].usage, "Essential for respiration in most life forms.");
}

void quizUser(Element elements[], int numberOfQuestions) {
    char answer[MAX_LEN];
    int score = 0;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Answer the following questions:\n\n");

    for (int i = 0; i < numberOfQuestions; i++) {
        printf("Question %d: What is the symbol of %s? ", i + 1, elements[i].name);
        scanf("%s", answer);
        if (strcmp(answer, elements[i].symbol) == 0) {
            printf("Correct! %s is represented by %s.\n", elements[i].name, elements[i].symbol);
            score++;
        } else {
            printf("Incorrect. The correct symbol is %s.\n", elements[i].symbol);
        }

        printf("What is the atomic number of %s? ", elements[i].name);
        int atomicNumber;
        scanf("%d", &atomicNumber);
        if (atomicNumber == elements[i].atomicNumber) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. The atomic number is %d.\n", elements[i].atomicNumber);
        }

        printf("Fun Fact: %s\n\n", elements[i].usage);
    }

    printf("You scored %d out of %d!\n", score, numberOfQuestions * 2);
    printf("Thank you for participating!\n");
}

int main() {
    Element elements[MAX_QUESTIONS];
    initializeElements(elements);
    quizUser(elements, MAX_QUESTIONS);
    return 0;
}