//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_ATTEMPTS 5

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    int atomic_weight;
    char category[10];
};

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        sprintf(elements[i].symbol, "X%d", i + 1);
        elements[i].name = 'X';
        elements[i].atomic_number = i + 1;
        elements[i].atomic_weight = i * 10;
        sprintf(elements[i].category, "Unknown");
    }
}

int main() {
    srand(time(NULL));
    struct element elements[NUM_ELEMENTS];
    init_elements(elements);

    int score = 0;
    int attempts = 0;
    while (attempts < MAX_ATTEMPTS) {
        int index = rand() % NUM_ELEMENTS;
        struct element element = elements[index];

        printf("Element %d:\n", index + 1);
        printf("Symbol: %s\n", element.symbol);
        printf("Name: %c\n", element.name);
        printf("Atomic number: %d\n", element.atomic_number);
        printf("Atomic weight: %d\n", element.atomic_weight);
        printf("Category: %s\n\n", element.category);

        char input[10];
        scanf("%s", input);
        if (strcmp(input, element.symbol) == 0) {
            score++;
        }

        attempts++;
    }

    printf("Your score is %d out of %d.\n", score, NUM_ELEMENTS);
    return 0;
}