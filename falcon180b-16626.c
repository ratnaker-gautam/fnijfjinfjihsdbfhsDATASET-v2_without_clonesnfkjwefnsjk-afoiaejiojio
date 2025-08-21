//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_ATTEMPTS 5

struct element {
    char symbol[3];
    char name;
    int atomic_number;
};

void init_elements(struct element *elements) {
    int i;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].symbol[0] = 'A' + i;
        elements[i].symbol[1] = '\0';
        elements[i].name = 'A' + i;
        elements[i].atomic_number = i + 1;
    }
}

int main() {
    struct element elements[NUM_ELEMENTS];
    init_elements(elements);

    int num_attempts = 0;
    while (num_attempts < MAX_ATTEMPTS) {
        int score = 0;
        int correct_answers = 0;

        srand(time(NULL));
        int index = rand() % NUM_ELEMENTS;
        struct element current_element = elements[index];

        printf("Element %d:\n", current_element.atomic_number);
        printf("Symbol: %s\n", current_element.symbol);
        printf("Name: %c\n", current_element.name);

        char user_answer[4];
        scanf("%s", user_answer);

        if (strcmp(user_answer, current_element.symbol) == 0) {
            printf("Correct!\n");
            correct_answers++;
        } else {
            printf("Incorrect. The correct answer is %s.\n", current_element.symbol);
        }

        score = correct_answers * 10;
        printf("Your score is %d.\n", score);

        num_attempts++;
    }

    return 0;
}