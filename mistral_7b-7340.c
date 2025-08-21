//MISTRAL-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define NUM_ELEMENTS 118

typedef struct {
    char name[20];
    char symbol[3];
    int group;
} Element;

void init_elements(Element elements[]) {
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    elements[0].group = 1;

    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    elements[1].group = 18;

    // Add other elements here...
}

int find_element(const Element elements[], const char name[], const char symbol[]) {
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        if (strcmp(elements[i].name, name) == 0 || strcmp(elements[i].symbol, symbol) == 0) {
            return i;
        }
    }
    return -1;
}

void print_element(const Element element) {
    printf("%-20s %-3s Group %d\n", element.name, element.symbol, element.group);
}

int main() {
    Element elements[NUM_ELEMENTS];
    init_elements(elements);

    char name[20];
    char symbol[3];

    srand(time(NULL));
    int random_index = rand() % NUM_ELEMENTS;
    strcpy(name, elements[random_index].name);

    printf("Welcome to the C Periodic Table Quiz!\n");
    printf("Guess the name or symbol of the following element: \n");
    print_element(elements[random_index]);

    while (1) {
        scanf("%s", symbol);

        if (strlen(symbol) > 2) {
            printf("Invalid input. Please enter a single letter symbol or the name of the element.\n");
            continue;
        }

        int index = find_element(elements, name, symbol);

        if (index >= 0) {
            printf("Congratulations! You're correct.\n");
            break;
        } else {
            printf("Sorry, that's incorrect. The correct answer is: \n");
            print_element(elements[random_index]);
        }
    }

    return 0;
}