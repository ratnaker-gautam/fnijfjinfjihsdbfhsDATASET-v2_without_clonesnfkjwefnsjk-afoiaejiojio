//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

typedef struct {
    char symbol[3];
    char name;
    int atomic_number;
    int atomic_weight;
} Element;

Element elements[MAX_ELEMENTS];

void populate_elements() {
    int i = 0;

    // Hydrogen
    elements[i].symbol[0] = 'H';
    elements[i].symbol[1] = 'g';
    elements[i].symbol[2] = '\0';
    elements[i].name = 'H';
    elements[i].atomic_number = 1;
    elements[i].atomic_weight = 1.008;
    i++;

    // Helium
    elements[i].symbol[0] = 'He';
    elements[i].symbol[1] = 'l';
    elements[i].symbol[2] = '\0';
    elements[i].name = 'He';
    elements[i].atomic_number = 2;
    elements[i].atomic_weight = 4.003;
    i++;

    //...

    // Oganesson
    elements[i].symbol[0] = 'Og';
    elements[i].symbol[1] = 'g';
    elements[i].symbol[2] = '\0';
    elements[i].name = 'Og';
    elements[i].atomic_number = 118;
    elements[i].atomic_weight = 294;
}

void shuffle_elements(int n) {
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        Element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

int main() {
    srand(time(NULL));
    populate_elements();
    shuffle_elements(MAX_ELEMENTS);

    int score = 0;
    int total_questions = 10;

    for (int i = 0; i < total_questions; i++) {
        printf("Question %d: What is the symbol for element %d?\n", i+1, i+1);
        char input[4];
        scanf("%s", input);

        if (strcmp(input, elements[i].symbol) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. The correct answer is %s.\n", elements[i].symbol);
        }
    }

    printf("Your final score is %d out of %d.\n", score, total_questions);

    return 0;
}