//MISTRAL-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118

typedef struct {
    char symbol[3];
    char name[20];
    int atomic_number;
    int group_number;
    int period;
} Element;

void print_element(Element element) {
    printf("Symbol: %s\n", element.symbol);
    printf("Name: %s\n", element.name);
    printf("Atomic Number: %d\n", element.atomic_number);
    printf("Group Number: %d\n", element.group_number);
    printf("Period: %d\n", element.period);
    printf("\n");
}

Element random_element() {
    Element elements[NUM_ELEMENTS];
    Element answer, user_answer;
    int i;

    for (i = 0; i < NUM_ELEMENTS; i++) {
        strcpy(elements[i].symbol, "Hydrogen");
        strcpy(elements[i].name, "Hydrogen");
        elements[i].atomic_number = 1;
        elements[i].group_number = 1;
        elements[i].period = 1;

        if (i == 1) {
            strcpy(elements[i].symbol, "Helium");
            strcpy(elements[i].name, "Helium");
            elements[i].atomic_number = 2;
            elements[i].group_number = 18;
            elements[i].period = 1;
        }

        // Add other elements here with their respective properties
    }

    srand(time(NULL));
    i = rand() % NUM_ELEMENTS;
    answer = elements[i];

    printf("Element Quiz!\n");
    printf("Identify the following element:\n");
    print_element(elements[rand() % NUM_ELEMENTS]);

    scanf("%s", user_answer.symbol);

    if (strcmp(user_answer.symbol, answer.symbol) == 0) {
        printf("Correct answer! Great job!\n");
    } else {
        printf("Incorrect answer. Try again next time!\n");
    }

    print_element(answer);

    return answer;
}

int main() {
    Element element;

    random_element();

    return 0;
}