//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118

typedef struct {
    char symbol[3];
    char name[20];
    int atomicNumber;
    float atomicWeight;
    char category[20];
} Element;

Element elements[MAX_ELEMENTS];

void initializeElements() {
    // Basic example: Adding 10 elements for demonstration
    strcpy(elements[0].symbol, "H");
    strcpy(elements[0].name, "Hydrogen");
    elements[0].atomicNumber = 1;
    elements[0].atomicWeight = 1.008;
    strcpy(elements[0].category, "Nonmetal");

    strcpy(elements[1].symbol, "He");
    strcpy(elements[1].name, "Helium");
    elements[1].atomicNumber = 2;
    elements[1].atomicWeight = 4.0026;
    strcpy(elements[1].category, "Noble Gas");

    strcpy(elements[2].symbol, "Li");
    strcpy(elements[2].name, "Lithium");
    elements[2].atomicNumber = 3;
    elements[2].atomicWeight = 6.94;
    strcpy(elements[2].category, "Alkali Metal");

    strcpy(elements[3].symbol, "Be");
    strcpy(elements[3].name, "Beryllium");
    elements[3].atomicNumber = 4;
    elements[3].atomicWeight = 9.0122;
    strcpy(elements[3].category, "Alkaline Earth Metal");

    strcpy(elements[4].symbol, "B");
    strcpy(elements[4].name, "Boron");
    elements[4].atomicNumber = 5;
    elements[4].atomicWeight = 10.81;
    strcpy(elements[4].category, "Metalloid");

    strcpy(elements[5].symbol, "C");
    strcpy(elements[5].name, "Carbon");
    elements[5].atomicNumber = 6;
    elements[5].atomicWeight = 12.01;
    strcpy(elements[5].category, "Nonmetal");

    strcpy(elements[6].symbol, "N");
    strcpy(elements[6].name, "Nitrogen");
    elements[6].atomicNumber = 7;
    elements[6].atomicWeight = 14.007;
    strcpy(elements[6].category, "Nonmetal");

    strcpy(elements[7].symbol, "O");
    strcpy(elements[7].name, "Oxygen");
    elements[7].atomicNumber = 8;
    elements[7].atomicWeight = 15.999;
    strcpy(elements[7].category, "Nonmetal");

    strcpy(elements[8].symbol, "F");
    strcpy(elements[8].name, "Fluorine");
    elements[8].atomicNumber = 9;
    elements[8].atomicWeight = 18.998;
    strcpy(elements[8].category, "Nonmetal");

    strcpy(elements[9].symbol, "Ne");
    strcpy(elements[9].name, "Neon");
    elements[9].atomicNumber = 10;
    elements[9].atomicWeight = 20.180;
    strcpy(elements[9].category, "Noble Gas");
}

void quizUser() {
    char response[100];
    int score = 0;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Answer with the full name of the element based on its atomic number.\n");

    for (int i = 0; i < 10; i++) {
        printf("What is the name of the element with atomic number %d? ", elements[i].atomicNumber);
        fgets(response, sizeof(response), stdin);
        strtok(response, "\n"); // remove newline character from input

        if (strcmp(response, elements[i].name) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer is %s.\n", elements[i].name);
        }
    }

    printf("Your score: %d out of 10\n", score);
}

void displayElements() {
    printf("Periodic Table Elements:\n");
    for (int i = 0; i < 10; i++) {
        printf("Atomic Number: %d, Symbol: %s, Name: %s, Atomic Weight: %.2f, Category: %s\n",
               elements[i].atomicNumber, elements[i].symbol, elements[i].name,
               elements[i].atomicWeight, elements[i].category);
    }
}

int main() {
    int choice;
    initializeElements();

    while (1) {
        printf("\nMenu:\n");
        printf("1. Display Elements\n");
        printf("2. Take Quiz\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline character left by scanf

        switch (choice) {
            case 1:
                displayElements();
                break;
            case 2:
                quizUser();
                break;
            case 3:
                printf("Thank you for playing!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}