//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 118 // number of elements in the periodic table

struct element {
    char name[10];
    char symbol[3];
    int atomic_number;
    float atomic_weight;
};

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < SIZE; i++) {
        elements[i].atomic_number = i + 1;
    }
}

void print_element(struct element element) {
    printf("Name: %s\n", element.name);
    printf("Symbol: %s\n", element.symbol);
    printf("Atomic Number: %d\n", element.atomic_number);
    printf("Atomic Weight: %.2f\n\n", element.atomic_weight);
}

int main() {
    srand(time(NULL));

    struct element elements[SIZE];
    init_elements(elements);

    int num_elements = rand() % SIZE + 1; // randomly choose the number of elements to quiz

    int correct_answers = 0;

    printf("Welcome to the Romantic Periodic Table Quiz!\n\n");

    while (num_elements > 0) {
        int index = rand() % SIZE;
        struct element element = elements[index];

        printf("Question %d:\n", num_elements);
        printf("What is the name of the element with symbol '%s'?\n", element.symbol);

        char answer[10];
        scanf("%s", answer);

        if (strcmp(answer, element.name) == 0) {
            printf("Correct!\n");
            correct_answers++;
        } else {
            printf("Incorrect. The correct answer is '%s'.\n", element.name);
        }

        num_elements--;
    }

    printf("\nYou got %d out of %d correct!\n", correct_answers, num_elements);

    return 0;
}