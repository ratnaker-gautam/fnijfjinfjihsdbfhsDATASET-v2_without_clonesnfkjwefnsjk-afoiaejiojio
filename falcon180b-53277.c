//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_ATTEMPTS 10
#define MAX_LEN 100

struct element {
    char symbol[MAX_LEN];
    char name[MAX_LEN];
    int atomic_number;
    int group;
};

void initialize_elements(struct element *elements) {
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name[0] = '\0';
        elements[i].atomic_number = 0;
        elements[i].group = 0;
    }
}

int read_elements_from_file(struct element *elements, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        return 1;
    }

    int count = 0;
    while (fscanf(file, "%s %s %d %d\n", elements[count].symbol, elements[count].name, &elements[count].atomic_number, &elements[count].group) == 4) {
        count++;
    }

    if (count!= MAX_ELEMENTS) {
        printf("Error: read %d elements, expected %d\n", count, MAX_ELEMENTS);
        return 1;
    }

    fclose(file);
    return 0;
}

int main() {
    struct element elements[MAX_ELEMENTS];
    initialize_elements(elements);

    int attempts = 0;
    while (attempts < MAX_ATTEMPTS) {
        int index = rand() % MAX_ELEMENTS;
        struct element *element = &elements[index];

        printf("Periodic Table Quiz\n");
        printf("What is the symbol for %s?\n", element->name);

        char answer[MAX_LEN];
        fgets(answer, MAX_LEN, stdin);
        fgets(answer, MAX_LEN, stdin); // discard newline

        if (strcmp(answer, element->symbol) == 0) {
            printf("Correct!\n");
        } else {
            printf("Incorrect. The correct answer is %s.\n", element->symbol);
        }

        attempts++;
    }

    return 0;
}