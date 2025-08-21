//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 30
#define MAX_SYMBOL_LENGTH 3
#define MAX_ATOMIC_NUMBER_LENGTH 4

struct element {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    char atomic_number[MAX_ATOMIC_NUMBER_LENGTH];
};

void generate_elements(struct element *elements) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].name[0] = '\0';
        elements[i].symbol[0] = '\0';
        elements[i].atomic_number[0] = '\0';
    }

    elements[0].name[0] = 'H';
    elements[0].symbol[0] = 'H';
    elements[0].atomic_number[0] = '1';
    elements[0].atomic_number[1] = '\0';

    elements[1].name[0] = 'He';
    elements[1].symbol[0] = 'He';
    elements[1].atomic_number[0] = '2';
    elements[1].atomic_number[1] = '\0';

    // Generate remaining elements randomly
    srand(time(NULL));
    for (i = 2; i < MAX_ELEMENTS; i++) {
        int j;
        for (j = 0; j < MAX_NAME_LENGTH; j++) {
            char c = rand() % 26 + 'A';
            elements[i].name[j] = c;
        }
        elements[i].name[MAX_NAME_LENGTH - 1] = '\0';

        elements[i].symbol[0] = rand() % 26 + 'A';
        elements[i].symbol[1] = rand() % 26 + 'A';
        elements[i].symbol[2] = rand() % 26 + 'A';
        elements[i].symbol[MAX_SYMBOL_LENGTH - 1] = '\0';

        int k;
        for (k = 0; k < MAX_ATOMIC_NUMBER_LENGTH; k++) {
            char c = rand() % 10 + '0';
            elements[i].atomic_number[k] = c;
        }
        elements[i].atomic_number[MAX_ATOMIC_NUMBER_LENGTH - 1] = '\0';
    }
}

void display_elements(struct element *elements) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        printf("Element %d:\n", i + 1);
        printf("Name: %s\n", elements[i].name);
        printf("Symbol: %s\n", elements[i].symbol);
        printf("Atomic Number: %s\n\n", elements[i].atomic_number);
    }
}

int main(void) {
    struct element elements[MAX_ELEMENTS];
    generate_elements(elements);
    display_elements(elements);

    return 0;
}