//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_ATTEMPTS 5

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    char category[20];
};

void generate_table(struct element elements[]) {
    int i, j;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].symbol[0] = 'A' + i;
        elements[i].symbol[1] = '\0';
        elements[i].name = 'A' + i;
        elements[i].atomic_number = i + 1;
        if (i < 18) {
            strcpy(elements[i].category, "Nonmetal");
        } else if (i >= 18 && i < 36) {
            strcpy(elements[i].category, "Noble gas");
        } else if (i >= 36 && i < 54) {
            strcpy(elements[i].category, "Metalloid");
        } else if (i >= 54 && i < 86) {
            strcpy(elements[i].category, "Metal");
        } else if (i >= 86 && i < 118) {
            strcpy(elements[i].category, "Lanthanide");
        } else {
            strcpy(elements[i].category, "Actinide");
        }
    }
}

int main() {
    struct element elements[NUM_ELEMENTS];
    generate_table(elements);

    int num_attempts = 0;
    int num_correct = 0;
    int current_element = rand() % NUM_ELEMENTS;

    printf("Welcome to the Periodic Table Quiz!\n");
    while (num_attempts < MAX_ATTEMPTS) {
        if (num_attempts == 0) {
            printf("Question %d: What is the symbol for element %d?\n", num_attempts + 1, current_element + 1);
        } else {
            printf("Question %d: What is the name of element %s?\n", num_attempts + 1, elements[current_element].symbol);
        }

        char answer[20];
        scanf("%s", answer);

        if (num_attempts == 0) {
            if (strcmp(answer, elements[current_element].symbol) == 0) {
                num_correct++;
            }
        } else {
            if (strcmp(answer, elements[current_element].name) == 0) {
                num_correct++;
            }
        }

        num_attempts++;
        current_element = rand() % NUM_ELEMENTS;
    }

    printf("You got %d out of %d questions correct.\n", num_correct, MAX_ATTEMPTS);

    return 0;
}