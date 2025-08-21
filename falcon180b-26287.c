//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

typedef struct {
    char name[3];
    int atomic_number;
    char symbol;
} Element;

Element elements[MAX_ELEMENTS];

void init_elements() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].atomic_number = i + 1;
        sprintf(elements[i].name, "%2d", i + 1);
        elements[i].symbol = 'A' + i;
    }
}

void print_element(Element e) {
    printf("%-2s %-10s %-2s\n", e.symbol, e.name, e.symbol);
}

int main() {
    srand(time(NULL));
    init_elements();

    int num_questions = rand() % 10 + 1;
    int correct_answers = 0;

    printf("Periodic Table Quiz\n");
    printf("-----------------\n");

    for (int i = 0; i < num_questions; i++) {
        Element e = elements[rand() % MAX_ELEMENTS];
        printf("Question %d: What element has the symbol '%c' and atomic number %d?\n", i + 1, e.symbol, e.atomic_number);

        char answer[4];
        scanf("%s", answer);

        if (strcmp(answer, e.name) == 0) {
            correct_answers++;
        }
    }

    printf("\nYou got %d out of %d correct!\n", correct_answers, num_questions);

    return 0;
}