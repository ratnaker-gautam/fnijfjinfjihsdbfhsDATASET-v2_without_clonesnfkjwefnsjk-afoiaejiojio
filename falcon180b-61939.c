//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_ATTEMPTS 5

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    char category[10];
};

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name = '\0';
        elements[i].atomic_number = 0;
        elements[i].category[0] = '\0';
    }
}

void load_elements(struct element elements[], char filename[]) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error loading elements file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        sscanf(line, "%s %c %d %s", elements[i].symbol, &elements[i].name, &elements[i].atomic_number, elements[i].category);
        i++;
    }

    fclose(fp);
}

int compare_elements(const void *a, const void *b) {
    struct element *e1 = (struct element *)a;
    struct element *e2 = (struct element *)b;

    return strcmp(e1->symbol, e2->symbol);
}

int main() {
    srand(time(NULL));

    struct element elements[MAX_ELEMENTS];
    init_elements(elements);

    char filename[20] = "elements.txt";
    load_elements(elements, filename);

    qsort(elements, MAX_ELEMENTS, sizeof(struct element), compare_elements);

    int score = 0;
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        int index = rand() % MAX_ELEMENTS;
        printf("What is the symbol for element #%d? ", index + 1);
        char answer[4];
        scanf("%s", answer);

        if (strcmp(answer, elements[index].symbol) == 0) {
            score++;
        } else {
            printf("Incorrect! The correct answer is %s.\n", elements[index].symbol);
        }

        attempts++;
    }

    printf("Your final score is %d out of %d.\n", score, MAX_ELEMENTS);

    return 0;
}