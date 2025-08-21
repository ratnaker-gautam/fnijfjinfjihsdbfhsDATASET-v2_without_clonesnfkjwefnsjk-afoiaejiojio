//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 118
#define MAX_ATTEMPTS 10
#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    char symbol[MAX_LENGTH];
    int atomic_number;
    int group;
    int period;
} Element;

Element elements[MAX_ELEMENTS];

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].atomic_number = i + 1;
        strcpy(elements[i].name, "Element ");
        sprintf(elements[i].symbol, "E%d", i + 1);
        elements[i].group = rand() % 20 + 1;
        elements[i].period = rand() % 7 + 1;
    }

    int num_attempts = 0;
    char input[MAX_LENGTH];

    while (num_attempts < MAX_ATTEMPTS &&!feof(stdin)) {
        printf("Enter an element name or symbol: ");
        fgets(input, MAX_LENGTH, stdin);

        char *name = strtok(input, " ");
        char *symbol = strtok(NULL, " ");

        if (name == NULL || symbol == NULL) {
            printf("Invalid input. Please enter an element name or symbol.\n");
            continue;
        }

        int found = 0;
        int j;
        for (j = 0; j < MAX_ELEMENTS; j++) {
            if (strcmp(name, elements[j].name) == 0 || strcmp(symbol, elements[j].symbol) == 0) {
                found = 1;
                break;
            }
        }

        if (found) {
            printf("Element found!\n");
            printf("Name: %s\n", elements[j].name);
            printf("Symbol: %s\n", elements[j].symbol);
            printf("Atomic number: %d\n", elements[j].atomic_number);
            printf("Group: %d\n", elements[j].group);
            printf("Period: %d\n", elements[j].period);
            num_attempts++;
        } else {
            printf("Element not found.\n");
        }
    }

    if (num_attempts == MAX_ATTEMPTS) {
        printf("Game over. You lose.\n");
    } else {
        printf("Game over. You win!\n");
    }

    return 0;
}