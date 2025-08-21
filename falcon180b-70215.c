//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define MAX_ATTEMPTS 5
#define MAX_NAME_LENGTH 100

struct element {
    char name[MAX_NAME_LENGTH];
    char symbol;
    int atomic_number;
};

struct element elements[MAX_ELEMENTS];

int load_elements() {
    FILE *fp = fopen("elements.txt", "r");
    if (fp == NULL) {
        printf("Error loading elements.\n");
        exit(1);
    }

    int count = 0;
    char line[MAX_NAME_LENGTH];
    while (fgets(line, MAX_NAME_LENGTH, fp)!= NULL) {
        elements[count].name[0] = '\0';
        strcat(elements[count].name, line);
        elements[count].atomic_number = atoi(line);
        elements[count].symbol = tolower(line[0]);
        count++;
    }

    fclose(fp);
    return count;
}

int main() {
    srand(time(NULL));

    int num_elements = load_elements();

    int num_attempts = 0;
    int num_correct = 0;
    int score = 0;

    while (num_attempts < MAX_ATTEMPTS) {
        int index = rand() % num_elements;
        struct element *element = &elements[index];

        printf("Question %d:\n", num_attempts + 1);
        printf("Symbol: %c\n", element->symbol);
        printf("Atomic number: %d\n", element->atomic_number);
        printf("Name: ");
        char input[MAX_NAME_LENGTH];
        fgets(input, MAX_NAME_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, element->name) == 0) {
            num_correct++;
            score += 10;
        } else {
            printf("Incorrect. The correct answer is %s.\n", element->name);
        }

        num_attempts++;
    }

    printf("\nYou got %d out of %d correct.\n", num_correct, MAX_ELEMENTS);
    printf("Your score is %d.\n", score);

    return 0;
}