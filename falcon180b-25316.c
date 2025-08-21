//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118

struct element {
    char name[3];
    char symbol;
    int atomic_number;
    float atomic_weight;
};

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].name[0] = '\0';
        elements[i].symbol = '\0';
        elements[i].atomic_number = 0;
        elements[i].atomic_weight = 0;
    }
}

void load_elements(struct element elements[]) {
    FILE *fp = fopen("elements.txt", "r");
    if (fp == NULL) {
        printf("Error loading elements.\n");
        exit(1);
    }

    int i = 0;
    while (fscanf(fp, "%s %c %d %f\n", elements[i].name, &elements[i].symbol, &elements[i].atomic_number, &elements[i].atomic_weight) == 4) {
        i++;
    }

    fclose(fp);
}

int main() {
    struct element elements[NUM_ELEMENTS];
    init_elements(elements);
    load_elements(elements);

    int num_questions = 10;
    int correct_answers = 0;

    srand(time(NULL));
    int indices[NUM_ELEMENTS];
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        indices[i] = i;
    }

    for (int i = 0; i < num_questions; i++) {
        int index = rand() % NUM_ELEMENTS;
        struct element question_element = elements[index];

        printf("Question %d:\n", i + 1);
        printf("Name: %s\n", question_element.name);
        printf("Symbol: %c\n", question_element.symbol);
        printf("Atomic Number: %d\n", question_element.atomic_number);
        printf("Atomic Weight: %.2f\n", question_element.atomic_weight);

        char user_answer[4];
        scanf("%s", user_answer);

        if (strcmp(user_answer, question_element.symbol) == 0) {
            correct_answers++;
        }
    }

    printf("\nYou got %d out of %d correct.\n", correct_answers, num_questions);

    return 0;
}