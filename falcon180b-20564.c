//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 30
#define MAX_SYMBOL_LENGTH 3
#define MAX_ATOMIC_NUMBER_LENGTH 4
#define MAX_ATOMIC_WEIGHT_LENGTH 7
#define MAX_ELEMENT_CATEGORY_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    int atomic_number;
    float atomic_weight;
    char element_category[MAX_ELEMENT_CATEGORY_LENGTH];
} Element;

Element elements[MAX_ELEMENTS];

void initialize_elements() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].atomic_number = 0;
        elements[i].atomic_weight = 0;
        strcpy(elements[i].name, "");
        strcpy(elements[i].symbol, "");
        strcpy(elements[i].element_category, "");
    }
}

void read_elements_from_file(char* filename) {
    FILE* file;
    char line[100];
    int i = 0;
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }
    while (fgets(line, 100, file)!= NULL) {
        if (i >= MAX_ELEMENTS) {
            printf("Error: too many elements in file.\n");
            exit(1);
        }
        sscanf(line, "%s %s %d %f %s", elements[i].name, elements[i].symbol, &elements[i].atomic_number, &elements[i].atomic_weight, elements[i].element_category);
        i++;
    }
    fclose(file);
}

void generate_quiz() {
    int num_questions = rand() % 11 + 10;
    int correct_answers = 0;
    int i;
    Element* element;
    char answer[MAX_NAME_LENGTH];
    for (i = 0; i < num_questions; i++) {
        element = &elements[rand() % MAX_ELEMENTS];
        printf("Question %d: What is the name of the element with symbol '%s'?\n", i + 1, element->symbol);
        strcpy(answer, element->name);
        strcat(answer, "\n");
        if (scanf("%s", answer) == 1 && strcmp(answer, element->name) == 0) {
            correct_answers++;
        }
    }
    printf("You got %d out of %d questions correct.\n", correct_answers, num_questions);
}

int main() {
    srand(time(NULL));
    initialize_elements();
    read_elements_from_file("elements.txt");
    generate_quiz();
    return 0;
}