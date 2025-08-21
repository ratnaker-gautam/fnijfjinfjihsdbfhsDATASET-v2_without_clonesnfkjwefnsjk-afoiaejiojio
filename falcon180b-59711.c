//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    int atomic_weight;
};

void init_elements(struct element *elements) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name = '\0';
        elements[i].atomic_number = 0;
        elements[i].atomic_weight = 0;
    }
}

void read_elements_file(FILE *file, struct element *elements) {
    char line[100];
    int i = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (i >= MAX_ELEMENTS) {
            break;
        }
        sscanf(line, "%s%c%d%d", elements[i].symbol, &elements[i].name, &elements[i].atomic_number, &elements[i].atomic_weight);
        i++;
    }
}

int main() {
    srand(time(NULL));

    struct element elements[MAX_ELEMENTS];
    init_elements(elements);

    FILE *file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open elements file.\n");
        return 1;
    }

    read_elements_file(file, elements);
    fclose(file);

    int num_questions = rand() % 10 + 1;
    int correct_answers = 0;

    for (int i = 0; i < num_questions; i++) {
        int index = rand() % MAX_ELEMENTS;
        printf("Question %d: What is the symbol for element %d?\n", i + 1, elements[index].atomic_number);

        char answer[4];
        scanf("%s", answer);

        if (strcmp(answer, elements[index].symbol) == 0) {
            correct_answers++;
        }
    }

    printf("You got %d out of %d questions correct.\n", correct_answers, num_questions);

    return 0;
}