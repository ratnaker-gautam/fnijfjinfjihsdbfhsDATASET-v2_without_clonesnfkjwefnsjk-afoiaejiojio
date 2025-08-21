//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_ATTEMPTS 5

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

void load_elements(struct element elements[]) {
    FILE *file;
    char line[100];
    int i = 0;

    file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error loading elements file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        sscanf(line, "%s %c %d %d %d", elements[i].symbol, &(elements[i].name), &(elements[i].atomic_number), &(elements[i].group), &(elements[i].period));
        i++;
    }

    fclose(file);
}

int get_random_element(struct element elements[]) {
    return rand() % MAX_ELEMENTS;
}

void print_element(struct element element) {
    printf("Symbol: %s\n", element.symbol);
    printf("Name: %c\n", element.name);
    printf("Atomic Number: %d\n", element.atomic_number);
    printf("Group: %d\n", element.group);
    printf("Period: %d\n\n", element.period);
}

int main() {
    struct element elements[MAX_ELEMENTS];
    init_elements(elements);
    load_elements(elements);

    srand(time(NULL));

    int attempts = 0;
    int correct_answers = 0;
    int element_index;

    while (attempts < MAX_ATTEMPTS) {
        element_index = get_random_element(elements);
        print_element(elements[element_index]);

        char answer[3];
        printf("Enter the symbol of the element: ");
        scanf("%s", answer);

        if (strcmp(answer, elements[element_index].symbol) == 0) {
            correct_answers++;
        } else {
            printf("Incorrect. The correct answer is %s.\n", elements[element_index].symbol);
        }

        attempts++;
    }

    printf("You got %d out of %d correct.\n", correct_answers, MAX_ATTEMPTS);

    return 0;
}