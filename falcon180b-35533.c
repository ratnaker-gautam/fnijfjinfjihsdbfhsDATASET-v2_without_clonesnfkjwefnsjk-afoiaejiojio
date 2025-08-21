//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define ELEMENT_NAME_LENGTH 3

typedef struct {
    char name[ELEMENT_NAME_LENGTH];
    char symbol;
    int atomic_number;
    int atomic_mass;
    char category[ELEMENT_NAME_LENGTH];
} Element;

void generate_elements(Element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol = 'A' + i;
        elements[i].atomic_number = i + 1;
        elements[i].atomic_mass = i * 10;
        elements[i].category[0] = '\0';
    }
}

void print_element(Element element) {
    printf("Name: %s\n", element.name);
    printf("Symbol: %c\n", element.symbol);
    printf("Atomic Number: %d\n", element.atomic_number);
    printf("Atomic Mass: %d\n", element.atomic_mass);
    printf("Category: %s\n\n", element.category);
}

int main() {
    Element elements[MAX_ELEMENTS];
    generate_elements(elements);

    srand(time(NULL));
    int num_elements = rand() % MAX_ELEMENTS + 1;

    printf("Periodic Table Quiz\n");
    printf("=================\n");

    int score = 0;
    int i;
    for (i = 0; i < num_elements; i++) {
        int index = rand() % MAX_ELEMENTS;
        printf("Question %d:\n", i + 1);
        print_element(elements[index]);
        char input[ELEMENT_NAME_LENGTH];
        printf("Enter the name of the element: ");
        scanf("%s", input);

        if (strcmp(input, elements[index].name) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect.\n");
        }
    }

    printf("\nYour final score is: %d out of %d\n", score, num_elements);

    return 0;
}