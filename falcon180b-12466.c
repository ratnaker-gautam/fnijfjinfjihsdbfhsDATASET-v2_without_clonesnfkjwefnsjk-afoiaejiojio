//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

struct element {
    char name[20];
    char symbol[3];
    int atomic_number;
    int atomic_weight;
};

void init_elements(struct element elements[MAX_ELEMENTS]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].atomic_number = i + 1;
        elements[i].atomic_weight = i + 1;
    }
}

void print_element(const struct element *element) {
    printf("Name: %s\n", element->name);
    printf("Symbol: %s\n", element->symbol);
    printf("Atomic Number: %d\n", element->atomic_number);
    printf("Atomic Weight: %d\n\n", element->atomic_weight);
}

int main() {
    srand(time(NULL));
    struct element elements[MAX_ELEMENTS];
    init_elements(elements);

    int num_elements = rand() % MAX_ELEMENTS + 1;
    int correct_answers = 0;

    printf("Welcome to the Periodic Table Quiz!\n\n");

    while (num_elements > 0) {
        int index = rand() % MAX_ELEMENTS;
        struct element *element = &elements[index];

        printf("Question %d:\n", num_elements);
        print_element(element);

        char answer[20];
        scanf(" %[^\n]", answer);

        if (strcmp(answer, element->name) == 0 || strcmp(answer, element->symbol) == 0) {
            correct_answers++;
        }

        num_elements--;
    }

    printf("\nYou answered %d out of %d questions correctly.\n", correct_answers, num_elements);

    return 0;
}