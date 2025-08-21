//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: random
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

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name = '\0';
        elements[i].atomic_number = 0;
        elements[i].atomic_weight = 0;
    }
}

void load_elements(struct element elements[], FILE *fp) {
    int i;
    char line[80];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (sscanf(line, "%s %c %d %d", elements[i].symbol, &elements[i].name, &elements[i].atomic_number, &elements[i].atomic_weight)!= 4) {
            printf("Error reading element data\n");
            exit(1);
        }
        i++;
    }
}

int main() {
    struct element elements[MAX_ELEMENTS];
    init_elements(elements);

    FILE *fp = fopen("elements.txt", "r");
    if (fp == NULL) {
        printf("Error opening elements file\n");
        exit(1);
    }

    load_elements(elements, fp);
    fclose(fp);

    int num_elements = 0;
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        if (elements[i].symbol[0]!= '\0') {
            num_elements++;
        }
    }

    int num_questions = rand() % num_elements + 1;
    printf("You will be asked %d questions\n", num_questions);

    int correct_answers = 0;

    for (int i = 0; i < num_questions; i++) {
        int index = rand() % num_elements;
        struct element question_element = elements[index];
        printf("Question %d: What is the symbol for %s?\n", i+1, question_element.name);
        char answer[4];
        scanf("%s", answer);
        if (strcmp(answer, question_element.symbol) == 0) {
            correct_answers++;
        }
    }

    printf("You got %d out of %d correct\n", correct_answers, num_questions);

    return 0;
}