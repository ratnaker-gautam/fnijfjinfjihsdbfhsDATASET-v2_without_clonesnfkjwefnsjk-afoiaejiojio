//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118

struct Element {
    char symbol[3];
    char name;
    int atomic_number;
    int atomic_weight;
};

void init_elements(struct Element elements[]) {
    int i;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].symbol[0] = 'A' + i;
        elements[i].symbol[1] = '\0';
        elements[i].name = 'A' + i;
        elements[i].atomic_number = i + 1;
        elements[i].atomic_weight = i * 10;
    }
}

void print_element(const struct Element *element) {
    printf("%-3s %-6s %-6d %-6d\n", element->symbol, element->name, element->atomic_number, element->atomic_weight);
}

int main() {
    srand(time(NULL));

    struct Element elements[NUM_ELEMENTS];
    init_elements(elements);

    int num_questions = 10;
    int correct_answers = 0;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions.\n", num_questions);

    int i;
    for (i = 0; i < num_questions; i++) {
        int index = rand() % NUM_ELEMENTS;
        const struct Element *element = &elements[index];

        printf("Question %d:\n", i + 1);
        print_element(element);

        char answer[4];
        scanf("%3s", answer);

        if (strcmp(answer, element->symbol) == 0) {
            correct_answers++;
        }
    }

    printf("\nYou got %d out of %d questions correct.\n", correct_answers, num_questions);

    return 0;
}