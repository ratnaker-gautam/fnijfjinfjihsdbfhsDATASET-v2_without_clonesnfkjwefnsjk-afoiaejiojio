//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 3
#define MAX_ATOMIC_NUMBER_LENGTH 4
#define MAX_ELEMENT_NAME_LENGTH 50

struct element {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    int atomic_number;
    char element_name[MAX_ELEMENT_NAME_LENGTH];
};

void generate_elements(struct element* elements) {
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].atomic_number = i + 1;
        sprintf(elements[i].symbol, "%c%d", 'A' + i % 26, i / 26);
        strcpy(elements[i].name, "Element ");
        strcat(elements[i].name, elements[i].symbol);
        strcpy(elements[i].element_name, "Unknown ");
    }
}

void shuffle_elements(struct element* elements) {
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        int j = rand() % NUM_ELEMENTS;
        struct element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

int main() {
    srand(time(NULL));
    struct element elements[NUM_ELEMENTS];
    generate_elements(elements);
    shuffle_elements(elements);

    int score = 0;
    int num_questions = 10;

    printf("Welcome to the Cyberpunk Periodic Table Quiz!\n");

    for (int i = 0; i < num_questions; i++) {
        int index = rand() % NUM_ELEMENTS;
        struct element* current_element = &elements[index];

        printf("Question %d:\n", i + 1);
        printf("Symbol: %s\n", current_element->symbol);
        printf("Atomic number: %d\n", current_element->atomic_number);

        char input[MAX_NAME_LENGTH];
        scanf(" %s", input);

        if (strcmp(input, current_element->name) == 0) {
            score++;
            printf("Correct!\n");
        } else {
            printf("Incorrect. The correct answer is %s.\n", current_element->name);
        }
    }

    printf("Your final score is %d out of %d.\n", score, num_questions);

    return 0;
}