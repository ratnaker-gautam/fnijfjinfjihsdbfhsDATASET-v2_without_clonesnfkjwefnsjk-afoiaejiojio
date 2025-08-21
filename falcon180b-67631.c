//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 30
#define MAX_SYMBOL_LENGTH 3
#define MAX_ATOMIC_NUMBER_LENGTH 4

struct element {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    char atomic_number[MAX_ATOMIC_NUMBER_LENGTH];
};

void populate_periodic_table(struct element *table) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        table[i].name[0] = '\0';
        table[i].symbol[0] = '\0';
        table[i].atomic_number[0] = '\0';
    }

    strcpy(table[0].name, "Hydrogen");
    strcpy(table[0].symbol, "H");
    strcpy(table[0].atomic_number, "1");

    strcpy(table[1].name, "Helium");
    strcpy(table[1].symbol, "He");
    strcpy(table[1].atomic_number, "2");

    // Populate the rest of the table...
}

int main() {
    struct element periodic_table[MAX_ELEMENTS];
    populate_periodic_table(periodic_table);

    int num_questions, i, j, correct_answers = 0;
    char answer[MAX_NAME_LENGTH];

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("How many questions would you like to answer? (1-10) ");
    scanf("%d", &num_questions);

    for (i = 0; i < num_questions; i++) {
        int random_index = rand() % MAX_ELEMENTS;
        struct element question = periodic_table[random_index];

        printf("Question %d:\n", i+1);
        printf("Name: %s\n", question.name);
        printf("Symbol: %s\n", question.symbol);
        printf("Atomic Number: %s\n", question.atomic_number);

        printf("Enter your answer: ");
        scanf("%s", answer);

        if (strcmp(answer, question.name) == 0 ||
            strcmp(answer, question.symbol) == 0 ||
            strcmp(answer, question.atomic_number) == 0) {
            correct_answers++;
        }
    }

    printf("You got %d out of %d questions correct!\n", correct_answers, num_questions);

    return 0;
}