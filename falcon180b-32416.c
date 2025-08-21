//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118 // Maximum number of elements in the periodic table

struct Element {
    char symbol[3];
    char name[20];
    int atomic_number;
    float atomic_weight;
};

void init_elements(struct Element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name[0] = '\0';
        elements[i].atomic_number = 0;
        elements[i].atomic_weight = 0.0;
    }
}

void load_elements(struct Element elements[], FILE *file) {
    int i;
    char line[100];
    fgets(line, 100, file); // Skip header line
    while (fgets(line, 100, file)!= NULL) {
        sscanf(line, "%s %s %d %f", elements[i].symbol, elements[i].name, &elements[i].atomic_number, &elements[i].atomic_weight);
        i++;
    }
}

int main() {
    srand(time(NULL));
    struct Element elements[MAX_ELEMENTS];
    init_elements(elements);
    FILE *file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error reading elements file.\n");
        return 1;
    }
    load_elements(elements, file);
    fclose(file);
    int num_questions = rand() % 10 + 1; // Generate random number of questions
    int correct_answers = 0;
    int user_answers[MAX_ELEMENTS];
    char user_input[4];
    for (int i = 0; i < num_questions; i++) {
        int index = rand() % MAX_ELEMENTS;
        while (elements[index].symbol[0] == '\0') { // Skip empty elements
            index = rand() % MAX_ELEMENTS;
        }
        printf("Question %d: What is the symbol for element %s?\n", i + 1, elements[index].name);
        scanf(" %s", user_input);
        if (strcmp(user_input, elements[index].symbol) == 0) {
            correct_answers++;
        }
        user_answers[i] = index;
    }
    printf("You got %d out of %d questions correct.\n", correct_answers, num_questions);
    return 0;
}