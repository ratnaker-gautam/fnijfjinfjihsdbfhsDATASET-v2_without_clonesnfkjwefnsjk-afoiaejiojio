//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: romantic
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

void load_elements(struct element elements[]) {
    FILE *file;
    char line[100];
    int i = 0;

    file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error loading elements.\n");
        exit(1);
    }

    while (fgets(line, 100, file)!= NULL) {
        sscanf(line, "%s %c %d %d %d", elements[i].symbol, &elements[i].name, &elements[i].atomic_number, &elements[i].group, &elements[i].period);
        i++;
    }

    fclose(file);
}

int get_random_element(struct element elements[]) {
    return rand() % MAX_ELEMENTS;
}

int main() {
    struct element elements[MAX_ELEMENTS];
    int attempts = 0;
    int correct_answers = 0;
    int user_answer;
    int random_index;

    init_elements(elements);
    load_elements(elements);

    srand(time(NULL));

    while (attempts < MAX_ATTEMPTS) {
        random_index = get_random_element(elements);
        if (elements[random_index].symbol[0] == '\0') {
            continue;
        }

        printf("Element %d: ", random_index + 1);
        printf("%s", elements[random_index].symbol);
        for (int i = 0; i < 3 - strlen(elements[random_index].symbol); i++) {
            printf(" ");
        }
        printf("(%c)\n", elements[random_index].name);

        printf("Enter your answer: ");
        scanf("%d", &user_answer);

        if (user_answer == random_index + 1) {
            correct_answers++;
        }

        attempts++;
    }

    printf("\nYou got %d out of %d correct.\n", correct_answers, MAX_ATTEMPTS);

    return 0;
}