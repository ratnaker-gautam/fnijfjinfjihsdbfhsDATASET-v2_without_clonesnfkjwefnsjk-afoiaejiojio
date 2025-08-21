//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

struct Element {
    char symbol[3];
    char name;
    int atomic_number;
    int atomic_weight;
};

void init_elements(struct Element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name = '\0';
        elements[i].atomic_number = 0;
        elements[i].atomic_weight = 0;
    }
}

void load_elements(struct Element elements[]) {
    FILE *file;
    char line[100];
    int i = 0;
    file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open elements file.\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), file)!= NULL) {
        sscanf(line, "%s%c%d%d", elements[i].symbol, &elements[i].name, &elements[i].atomic_number, &elements[i].atomic_weight);
        i++;
    }
    fclose(file);
}

int main() {
    struct Element elements[MAX_ELEMENTS];
    init_elements(elements);
    load_elements(elements);

    int num_questions = 10;
    int score = 0;

    srand(time(NULL));
    int indices[num_questions];
    for (int i = 0; i < num_questions; i++) {
        int index = rand() % MAX_ELEMENTS;
        while (elements[index].symbol[0] == '\0') {
            index = rand() % MAX_ELEMENTS;
        }
        indices[i] = index;
    }

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions.\n", num_questions);

    int j;
    for (j = 0; j < num_questions; j++) {
        int index = indices[j];
        printf("Question %d: What is the symbol for element #%d?\n", j + 1, elements[index].atomic_number);
        char answer[4];
        scanf("%s", answer);
        if (strcmp(answer, elements[index].symbol) == 0) {
            score++;
        }
    }

    printf("\nYou scored %d out of %d questions correct.\n", score, num_questions);

    return 0;
}