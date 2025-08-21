//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_ATTEMPTS 10

typedef struct {
    char name[50];
    char symbol[10];
    int atomic_number;
    int group;
    int period;
} Element;

Element elements[MAX_ELEMENTS];

void load_elements() {
    // Load elements data from a file or hardcode it here
}

void shuffle_elements() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        int j = rand() % MAX_ELEMENTS;
        Element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

void print_element(Element e) {
    printf("Name: %s\nSymbol: %s\nAtomic Number: %d\nGroup: %d\nPeriod: %d\n", e.name, e.symbol, e.atomic_number, e.group, e.period);
}

int main() {
    load_elements();
    shuffle_elements();

    int attempts = 0;
    int correct_answers = 0;

    while (attempts < MAX_ATTEMPTS && correct_answers < MAX_ELEMENTS) {
        Element e = elements[rand() % MAX_ELEMENTS];
        printf("Question %d: ", ++attempts);
        printf("What is the name of the element with symbol '%s'?\n", e.symbol);

        char answer[50];
        scanf("%s", answer);

        if (strcmp(answer, e.name) == 0) {
            correct_answers++;
            print_element(e);
        } else {
            printf("Incorrect answer.\n");
        }
    }

    printf("You got %d out of %d correct.\n", correct_answers, MAX_ELEMENTS);

    return 0;
}