//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

struct element {
    char symbol[3];
    char name[20];
    int atomic_number;
    int category;
};

void init_elements(struct element *elements) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name[0] = '\0';
        elements[i].atomic_number = 0;
        elements[i].category = 0;
    }
}

void read_elements(FILE *file, struct element *elements) {
    int i = 0;
    while (fscanf(file, "%s %s %d %d", elements[i].symbol, elements[i].name, &elements[i].atomic_number, &elements[i].category) == 4) {
        i++;
        if (i >= MAX_ELEMENTS) {
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    struct element elements[MAX_ELEMENTS];
    init_elements(elements);
    FILE *file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error opening elements file.\n");
        return 1;
    }
    read_elements(file, elements);
    fclose(file);

    int num_questions = rand() % 10 + 1;
    int score = 0;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions.\n", num_questions);

    int i;
    for (i = 0; i < num_questions; i++) {
        int index = rand() % MAX_ELEMENTS;
        struct element element = elements[index];
        char answer[20];
        strcpy(answer, element.name);
        strcat(answer, " (");
        strcat(answer, element.symbol);
        strcat(answer, ")");

        printf("Question %d: What is the name and symbol of element %d?\n", i+1, element.atomic_number);
        char input[50];
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, answer) == 0) {
            score++;
        }
    }

    printf("You scored %d out of %d.\n", score, num_questions);

    return 0;
}