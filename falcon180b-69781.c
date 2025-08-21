//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

struct element {
    char name[3];
    int atomic_number;
    int atomic_weight;
    char symbol;
};

void initialize_elements(struct element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].atomic_number = i + 1;
        elements[i].atomic_weight = i * 10;
        elements[i].symbol = 'A' + i;
        strncpy(elements[i].name, "El", 3);
    }
}

void print_element(struct element element) {
    printf("Name: %s\n", element.name);
    printf("Atomic Number: %d\n", element.atomic_number);
    printf("Atomic Weight: %d\n", element.atomic_weight);
    printf("Symbol: %c\n", element.symbol);
    printf("\n");
}

int main() {
    srand(time(NULL));

    struct element elements[MAX_ELEMENTS];
    initialize_elements(elements);

    int num_elements = rand() % MAX_ELEMENTS + 1;
    int num_questions = rand() % 5 + 1;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions about the elements.\n", num_questions);

    int correct_answers = 0;

    for (int i = 0; i < num_questions; i++) {
        int index = rand() % MAX_ELEMENTS;
        struct element element = elements[index];

        printf("Question %d:\n", i + 1);
        print_element(element);

        char answer;
        scanf("%c", &answer);

        if (answer == element.symbol) {
            printf("Correct!\n");
            correct_answers++;
        } else {
            printf("Incorrect. The correct answer is %c.\n", element.symbol);
        }
    }

    printf("You got %d out of %d questions correct.\n", correct_answers, num_questions);

    return 0;
}