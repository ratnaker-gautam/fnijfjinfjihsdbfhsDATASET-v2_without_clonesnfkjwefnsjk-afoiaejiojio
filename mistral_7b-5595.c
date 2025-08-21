//MISTRAL-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_WORD_LENGTH 20

typedef struct {
    char name[MAX_WORD_LENGTH];
    int atomic_number;
    char symbol[MAX_WORD_LENGTH];
    char type; // N, O, M, or R (metal, nonmetal, metalloid, or noble gas)
} Element;

Element elements[118];

void init_elements() {
    elements[0].atomic_number = 1;
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    elements[0].type = 'N';

    elements[1].atomic_number = 2;
    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    elements[1].type = 'N';

    // Fill in the rest of the elements here...

    // Helium is a noble gas, so the rest should be metals, nonmetals, and metalloids

    elements[2].atomic_number = 3;
    strcpy(elements[2].name, "Lithium");
    strcpy(elements[2].symbol, "Li");
    elements[2].type = 'M';

    elements[3].atomic_number = 4;
    strcpy(elements[3].name, "Beryllium");
    strcpy(elements[3].name, "Be");
    elements[3].type = 'M';

    // ...
}

int main() {
    int score = 0;
    int total_questions = 0;
    int random_index1, random_index2;
    char user_answer[MAX_WORD_LENGTH];

    init_elements();

    srand(time(NULL));

    printf("Welcome to the C Periodic Table Quiz!\n");
    printf("------------------------------------\n");

    while (total_questions < MAX_QUESTIONS) {
        random_index1 = rand() % 118;
        random_index2 = rand() % 4;

        while (elements[random_index1].type == elements[random_index2].type) {
            random_index1 = rand() % 118;
            random_index2 = rand() % 4;
        }

        printf("%d. Which element has the symbol '%s' and is a %s element?\n", total_questions + 1, elements[random_index1].symbol, elements[random_index2].type == 'M' ? "metal" : elements[random_index2].type == 'N' ? "nonmetal" : elements[random_index2].type == 'O' ? "metalloid" : "noble gas");

        scanf("%s", user_answer);

        if (strcmp(user_answer, elements[random_index1].symbol) == 0) {
            score++;
        }

        total_questions++;
    }

    printf("\nCongratulations! You answered %d out of %d questions correctly.\n", score, MAX_QUESTIONS);

    return 0;
}