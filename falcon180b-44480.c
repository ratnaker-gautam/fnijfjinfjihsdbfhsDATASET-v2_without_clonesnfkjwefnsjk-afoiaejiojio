//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    float atomic_weight;
};

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].symbol[0] = 'A' + i;
        elements[i].symbol[1] = '\0';
        elements[i].name = 'A' + i;
        elements[i].atomic_number = i + 1;
        elements[i].atomic_weight = (float)i * 1.00794;
    }
}

int main() {
    srand(time(0));
    struct element elements[NUM_ELEMENTS];
    init_elements(elements);

    int num_questions = 10;
    int score = 0;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions.\n", num_questions);

    int i;
    for (i = 0; i < num_questions; i++) {
        int index = rand() % NUM_ELEMENTS;
        struct element element = elements[index];

        char question[80];
        sprintf(question, "What is the symbol for element %d? ", element.atomic_number);
        char answer[4];
        strcpy(answer, element.symbol);

        printf("%s\n", question);
        char input[5];
        scanf("%s", input);

        if (strcmp(input, answer) == 0) {
            score++;
        }
    }

    printf("You scored %d out of %d questions.\n", score, num_questions);
    return 0;
}