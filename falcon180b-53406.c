//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118 // maximum number of elements in the periodic table

struct element {
    char symbol[3]; // element symbol (e.g. "H", "He", "Li", etc.)
    char name[20]; // element name (e.g. "Hydrogen", "Helium", "Lithium", etc.)
    int atomic_number; // atomic number of the element
    int atomic_mass; // atomic mass of the element
    char category[10]; // category of the element (e.g. "Nonmetal", "Metal", "Metalloid", etc.)
};

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name[0] = '\0';
        elements[i].atomic_number = 0;
        elements[i].atomic_mass = 0;
        elements[i].category[0] = '\0';
    }
}

void load_periodic_table(struct element elements[]) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("periodic_table.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open periodic_table.txt\n");
        exit(1);
    }

    while (fgets(line, 100, fp)!= NULL) {
        sscanf(line, "%s %s %d %d %s", elements[i].symbol, elements[i].name, &elements[i].atomic_number, &elements[i].atomic_mass, elements[i].category);
        i++;
    }

    fclose(fp);
}

int main() {
    struct element elements[MAX_ELEMENTS];
    init_elements(elements);
    load_periodic_table(elements);

    int num_questions;
    printf("How many questions do you want to answer? ");
    scanf("%d", &num_questions);

    int score = 0;
    int i;
    for (i = 0; i < num_questions; i++) {
        int index = rand() % MAX_ELEMENTS;
        printf("Question %d: What is the symbol for element %s?\n", i+1, elements[index].name);
        char answer[4];
        scanf("%s", answer);
        if (strcmp(answer, elements[index].symbol) == 0) {
            score++;
        }
    }

    printf("Your final score is: %d out of %d\n", score, num_questions);

    return 0;
}