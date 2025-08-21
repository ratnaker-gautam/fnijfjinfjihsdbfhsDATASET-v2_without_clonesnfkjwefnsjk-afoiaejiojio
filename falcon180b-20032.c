//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_SYMBOLS 3
#define MAX_ATOMIC_NUMBERS 10

struct element {
    char symbol[MAX_SYMBOLS];
    char name[MAX_ELEMENTS];
    int atomic_number;
};

int main() {
    char input[MAX_ELEMENTS];
    char *token;
    int count = 0;
    struct element elements[MAX_ELEMENTS];

    // initialize elements
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].atomic_number = -1;
    }

    // read elements from file
    FILE *file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(input, MAX_ELEMENTS, file)!= NULL) {
        token = strtok(input, " ");
        strcpy(elements[count].symbol, token);
        token = strtok(NULL, " ");
        strcpy(elements[count].name, token);
        elements[count].atomic_number = atoi(token);
        count++;
    }

    fclose(file);

    // shuffle elements
    for (int i = 0; i < count; i++) {
        int j = rand() % count;
        struct element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }

    // quiz
    int correct_answers = 0;
    int total_questions = 10;

    printf("Welcome to the Periodic Table Quiz!\n");

    for (int i = 0; i < total_questions; i++) {
        int index = rand() % count;
        printf("Question %d: What is the symbol for element %s?\n", i+1, elements[index].name);

        char answer[MAX_SYMBOLS];
        scanf(" %s", answer);

        if (strcmp(answer, elements[index].symbol) == 0) {
            printf("Correct!\n");
            correct_answers++;
        } else {
            printf("Incorrect. The correct answer is %s.\n", elements[index].symbol);
        }
    }

    printf("You got %d out of %d questions correct.\n", correct_answers, total_questions);

    return 0;
}