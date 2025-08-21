//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 10

typedef struct {
    char name[20];
    char symbol[3];
    char hint[100];
} Element;

void initializeElements(Element elements[]) {
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    strcpy(elements[0].hint, "Lightest and most abundant element in the universe.");

    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    strcpy(elements[1].hint, "Noble gas used in balloons.");

    strcpy(elements[2].name, "Lithium");
    strcpy(elements[2].symbol, "Li");
    strcpy(elements[2].hint, "Used in rechargeable batteries.");

    strcpy(elements[3].name, "Beryllium");
    strcpy(elements[3].symbol, "Be");
    strcpy(elements[3].hint, "Used in aerospace components.");

    strcpy(elements[4].name, "Carbon");
    strcpy(elements[4].symbol, "C");
    strcpy(elements[4].hint, "Central to all known life; basis of organic chemistry.");

    strcpy(elements[5].name, "Nitrogen");
    strcpy(elements[5].symbol, "N");
    strcpy(elements[5].hint, "Makes up about 78% of Earth's atmosphere.");

    strcpy(elements[6].name, "Oxygen");
    strcpy(elements[6].symbol, "O");
    strcpy(elements[6].hint, "Essential for respiration in most life forms.");

    strcpy(elements[7].name, "Fluorine");
    strcpy(elements[7].symbol, "F");
    strcpy(elements[7].hint, "The most electronegative element.");

    strcpy(elements[8].name, "Neon");
    strcpy(elements[8].symbol, "Ne");
    strcpy(elements[8].hint, "A noble gas used in neon lights.");

    strcpy(elements[9].name, "Sodium");
    strcpy(elements[9].symbol, "Na");
    strcpy(elements[9].hint, "Commonly found in table salt.");
}

void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void displayIntro() {
    printf("\n-----------------------------------------------------\n");
    printf("           WELCOME TO THE PERIODIC TABLE QUIZ       \n");
    printf("-----------------------------------------------------\n");
    printf("Guess the element based on the hints provided.\n");
    printf("Type 'exit' to quit at any time.\n\n");
}

void startQuiz(Element elements[]) {
    int score = 0;
    char guess[20];

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        printf("Hint: %s\n", elements[i].hint);
        printf("Your guess (element name or symbol): ");
        scanf("%s", guess);
        toUpperCase(guess);

        if (strcmp(guess, elements[i].name) == 0 || strcmp(guess, elements[i].symbol) == 0) {
            printf("Correct! 🎉\n");
            score += 10;
        } else if (strcmp(guess, "EXIT") == 0) {
            printf("Exiting the quiz. Your final score: %d\n", score);
            return;
        } else {
            printf("Incorrect. The correct answer was: %s (%s)\n", elements[i].name, elements[i].symbol);
        }
        printf("Current score: %d\n\n", score);
    }
    printf("Quiz complete! Your total score: %d\n", score);
}

int main() {
    Element elements[MAX_ELEMENTS];
    initializeElements(elements);
    
    displayIntro();
    startQuiz(elements);

    return 0;
}