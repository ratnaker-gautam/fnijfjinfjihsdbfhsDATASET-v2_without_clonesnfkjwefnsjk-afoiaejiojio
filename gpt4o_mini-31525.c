//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 10
#define MAX_QUIZZES 5

typedef struct {
    char name[20];
    char symbol[3];
    int atomic_number;
} Element;

void initialize_elements(Element elements[]) {
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    elements[0].atomic_number = 1;

    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    elements[1].atomic_number = 2;

    strcpy(elements[2].name, "Lithium");
    strcpy(elements[2].symbol, "Li");
    elements[2].atomic_number = 3;

    strcpy(elements[3].name, "Beryllium");
    strcpy(elements[3].symbol, "Be");
    elements[3].atomic_number = 4;

    strcpy(elements[4].name, "Boron");
    strcpy(elements[4].symbol, "B");
    elements[4].atomic_number = 5;

    strcpy(elements[5].name, "Carbon");
    strcpy(elements[5].symbol, "C");
    elements[5].atomic_number = 6;

    strcpy(elements[6].name, "Nitrogen");
    strcpy(elements[6].symbol, "N");
    elements[6].atomic_number = 7;

    strcpy(elements[7].name, "Oxygen");
    strcpy(elements[7].symbol, "O");
    elements[7].atomic_number = 8;

    strcpy(elements[8].name, "Fluorine");
    strcpy(elements[8].symbol, "F");
    elements[8].atomic_number = 9;

    strcpy(elements[9].name, "Neon");
    strcpy(elements[9].symbol, "Ne");
    elements[9].atomic_number = 10;
}

void quiz_user(Element elements[], int num_questions) {
    int score = 0;
    int asked[MAX_ELEMENTS] = {0}; // Track asked questions
    int count = 0;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions.\n\n", num_questions);

    while (count < num_questions) {
        int index = rand() % MAX_ELEMENTS; // Random index for question

        if (asked[index] == 1) {
            continue; // Skip already asked elements
        }

        asked[index] = 1; // Mark this element as asked
        count++;

        printf("Question %d: What is the symbol for %s?\n", count, elements[index].name);
        printf("Your answer: ");
        
        char answer[3];
        scanf("%s", answer);
        
        if (strcmp(answer, elements[index].symbol) == 0) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Wrong! The correct answer is %s.\n\n", elements[index].symbol);
        }
    }

    printf("Quiz finished! Your score: %d out of %d\n", score, num_questions);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Element elements[MAX_ELEMENTS];
    initialize_elements(elements);

    int num_questions = 5; // Set number of questions
    quiz_user(elements, num_questions);
    
    return 0;
}