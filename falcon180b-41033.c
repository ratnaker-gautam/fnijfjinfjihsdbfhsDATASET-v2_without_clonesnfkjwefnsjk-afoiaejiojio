//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

struct element {
    char name[3];
    int atomic_number;
    char symbol[3];
};

void init_elements(struct element *elements) {
    int i;

    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].atomic_number = i + 1;
    }
}

void print_element(struct element element) {
    printf("%-10s %-10s %d\n", element.name, element.symbol, element.atomic_number);
}

int main() {
    struct element elements[MAX_ELEMENTS];
    int num_elements;
    int i;

    init_elements(elements);

    srand(time(NULL));
    num_elements = rand() % MAX_ELEMENTS + 1;

    for (i = 0; i < num_elements; i++) {
        int index = rand() % MAX_ELEMENTS;
        struct element temp = elements[index];
        elements[index] = elements[i];
        elements[i] = temp;
    }

    printf("Periodic Table Quiz\n");
    printf("-------------------\n");

    int score = 0;
    int num_questions = 10;

    for (i = 0; i < num_questions; i++) {
        int index = rand() % MAX_ELEMENTS;
        struct element element = elements[index];

        printf("Question %d:\n", i + 1);
        printf("Name: ");
        scanf("%s", element.name);

        if (strcmp(element.name, "") == 0) {
            printf("Incorrect\n");
        } else if (strcmp(element.name, element.name) == 0) {
            printf("Correct! ");
            score++;
        } else {
            printf("Incorrect\n");
        }

        printf("\n");
    }

    printf("You scored %d out of %d\n", score, num_questions);

    return 0;
}