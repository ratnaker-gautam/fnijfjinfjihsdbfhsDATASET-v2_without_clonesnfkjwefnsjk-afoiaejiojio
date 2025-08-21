//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    int atomic_weight;
};

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name = '\0';
        elements[i].atomic_number = 0;
        elements[i].atomic_weight = 0;
    }
}

void load_elements(struct element elements[], const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open %s\n", filename);
        exit(1);
    }

    int line_number = 0;
    while (fgets(elements[line_number].symbol, 3, file)!= NULL) {
        elements[line_number].symbol[2] = '\0';
        line_number++;
    }

    fclose(file);

    for (int i = 0; i < line_number; i++) {
        elements[i].name = elements[i].symbol[0];
        elements[i].atomic_number = i + 1;
        elements[i].atomic_weight = rand() % 1000;
    }
}

int main() {
    srand(time(NULL));

    struct element elements[MAX_ELEMENTS];
    init_elements(elements);
    load_elements(elements, "elements.txt");

    int score = 0;
    int number_of_questions = rand() % 10 + 1;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Answer %d questions correctly to win.\n", number_of_questions);

    for (int i = 0; i < number_of_questions; i++) {
        int index = rand() % MAX_ELEMENTS;
        printf("Question %d: What is the symbol for element %d?\n", i+1, elements[index].atomic_number);
        char answer[4];
        scanf("%s", answer);

        if (strcmp(answer, elements[index].symbol) == 0) {
            score++;
        }
    }

    if (score >= number_of_questions) {
        printf("Congratulations! You got %d out of %d questions correct.\n", score, number_of_questions);
    } else {
        printf("Sorry, you only got %d out of %d questions correct.\n", score, number_of_questions);
    }

    return 0;
}