//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: lively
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

void load_elements(struct element elements[], char filename[]) {
    FILE *fp;
    char line[80];
    int i = 0;

    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        sscanf(line, "%s%c%d%d", elements[i].symbol, &elements[i].name, &elements[i].atomic_number, &elements[i].atomic_weight);
        i++;
    }

    fclose(fp);
}

int compare_elements(const void *a, const void *b) {
    struct element *e1 = (struct element *)a;
    struct element *e2 = (struct element *)b;

    return strcmp(e1->symbol, e2->symbol);
}

void quiz(struct element elements[], int num_elements) {
    int i, j, correct_answers = 0;
    char input[4];
    char correct_answer[4];

    srand(time(NULL));

    for (i = 0; i < num_elements; i++) {
        j = rand() % num_elements;

        while (i == j) {
            j = rand() % num_elements;
        }

        strcpy(input, elements[i].symbol);
        strcpy(correct_answer, elements[j].symbol);

        printf("What is the symbol for element %d? ", elements[j].atomic_number);
        scanf("%s", input);

        if (strcmp(input, correct_answer) == 0) {
            correct_answers++;
        }
    }

    printf("You got %d out of %d correct.\n", correct_answers, num_elements);
}

int main() {
    struct element elements[MAX_ELEMENTS];
    char filename[20] = "elements.txt";
    int num_elements;

    init_elements(elements);
    load_elements(elements, filename);
    num_elements = sizeof(elements) / sizeof(elements[0]);

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("How many elements would you like to be quizzed on? ");
    scanf("%d", &num_elements);

    if (num_elements > MAX_ELEMENTS) {
        printf("Sorry, the maximum number of elements is %d.\n", MAX_ELEMENTS);
        return 1;
    }

    for (int i = 0; i < num_elements; i++) {
        elements[i].atomic_number = i + 1;
    }

    qsort(elements, num_elements, sizeof(struct element), compare_elements);

    quiz(elements, num_elements);

    return 0;
}