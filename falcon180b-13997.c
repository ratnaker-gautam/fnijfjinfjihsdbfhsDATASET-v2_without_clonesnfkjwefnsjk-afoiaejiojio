//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_ATTEMPTS 10

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    int group;
    int period;
};

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name = '\0';
        elements[i].atomic_number = 0;
        elements[i].group = 0;
        elements[i].period = 0;
    }
}

void read_elements(FILE *file, struct element elements[]) {
    int i;
    char line[100];
    while (fgets(line, sizeof(line), file)!= NULL) {
        sscanf(line, "%s %c %d %d %d", elements[i].symbol, &elements[i].name, &elements[i].atomic_number, &elements[i].group, &elements[i].period);
        i++;
    }
}

int main() {
    srand(time(NULL));
    struct element elements[MAX_ELEMENTS];
    init_elements(elements);
    FILE *file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error: could not open elements file.\n");
        return 1;
    }
    read_elements(file, elements);
    fclose(file);

    int num_attempts = 0;
    while (num_attempts < MAX_ATTEMPTS) {
        int index = rand() % MAX_ELEMENTS;
        printf("What is the symbol for element %d? ", elements[index].atomic_number);
        char guess[3];
        scanf("%s", guess);
        if (strcmp(guess, elements[index].symbol) == 0) {
            printf("Correct!\n");
        } else {
            printf("Incorrect. The correct answer is %s.\n", elements[index].symbol);
        }
        num_attempts++;
    }

    return 0;
}