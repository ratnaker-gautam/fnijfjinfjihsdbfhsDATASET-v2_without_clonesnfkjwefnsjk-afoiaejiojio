//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

typedef struct {
    char *name;
    char *symbol;
    int atomic_number;
    char *category;
} Element;

void init_elements(Element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].name = malloc(50 * sizeof(char));
        elements[i].symbol = malloc(3 * sizeof(char));
        elements[i].atomic_number = i + 1;
        elements[i].category = malloc(20 * sizeof(char));
    }
}

void populate_elements(Element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        sprintf(elements[i].name, "Element %d", i + 1);
        sprintf(elements[i].symbol, "E%d", i + 1);
        if (i < 2) {
            strcpy(elements[i].category, "Nonmetal");
        } else if (i < 6) {
            strcpy(elements[i].category, "Metalloid");
        } else if (i < 86) {
            strcpy(elements[i].category, "Metal");
        } else if (i < 118) {
            strcpy(elements[i].category, "Nonmetal");
        }
    }
}

void print_element(Element element) {
    printf("Name: %s\nSymbol: %s\nAtomic Number: %d\nCategory: %s\n", element.name, element.symbol, element.atomic_number, element.category);
}

int main() {
    srand(time(NULL));

    Element elements[MAX_ELEMENTS];
    init_elements(elements);
    populate_elements(elements);

    int num_questions = rand() % 10 + 1;
    int score = 0;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions.\n", num_questions);

    int i;
    for (i = 0; i < num_questions; i++) {
        int index = rand() % MAX_ELEMENTS;
        printf("Question %d:\n", i + 1);
        print_element(elements[index]);
        char category[20];
        printf("What category does %s belong to? ", elements[index].name);
        scanf("%s", category);
        if (strcmp(category, elements[index].category) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect.\n");
        }
    }

    printf("You scored %d out of %d questions correctly.\n", score, num_questions);

    return 0;
}