//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118

struct element {
    char name[3];
    char symbol[3];
    int atomic_number;
    char category[20];
};

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].atomic_number = i + 1;
    }
}

void print_element(struct element element) {
    printf("Name: %s\n", element.name);
    printf("Symbol: %s\n", element.symbol);
    printf("Atomic Number: %d\n", element.atomic_number);
    printf("Category: %s\n\n", element.category);
}

int main() {
    struct element elements[NUM_ELEMENTS];
    init_elements(elements);

    int num_questions = 10;
    int correct_answers = 0;

    srand(time(NULL));
    int random_indices[num_questions];
    for (int i = 0; i < num_questions; i++) {
        int index = rand() % NUM_ELEMENTS;
        while (index == i) {
            index = rand() % NUM_ELEMENTS;
        }
        random_indices[i] = index;
    }

    for (int i = 0; i < num_questions; i++) {
        int index = random_indices[i];
        struct element element = elements[index];

        printf("Question %d:\n", i + 1);
        print_element(element);

        char answer[20];
        scanf("%s", answer);

        if (strcmp(answer, element.name) == 0 || strcmp(answer, element.symbol) == 0) {
            correct_answers++;
        }
    }

    printf("You got %d out of %d questions correct.\n", correct_answers, num_questions);

    return 0;
}