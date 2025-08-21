//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 118

typedef struct {
    char symbol[3];
    char name[20];
    int atomic_number;
    int atomic_weight;
} element;

element elements[MAX_ELEMENTS];

void read_elements() {
    FILE *fp = fopen("elements.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open elements.txt file.\n");
        exit(1);
    }

    int i = 0;
    char line[80];
    while (fgets(line, 80, fp)!= NULL) {
        if (i >= MAX_ELEMENTS) {
            printf("Error: Too many elements in elements.txt file.\n");
            exit(1);
        }
        strcpy(elements[i].symbol, line);
        elements[i].name[0] = '\0';
        i++;
    }

    fclose(fp);
}

int main() {
    int score = 0;
    int num_questions = 10;
    char answer[20];
    int correct_answers = 0;

    read_elements();

    printf("Welcome to the Periodic Table Quiz!\n\n");

    for (int i = 0; i < num_questions; i++) {
        int index = rand() % MAX_ELEMENTS;
        printf("Question %d: What is the symbol for element %d?\n", i+1, elements[index].atomic_number);
        scanf("%s", answer);
        if (strcmp(answer, elements[index].symbol) == 0) {
            correct_answers++;
        }
    }

    printf("\nYou got %d out of %d questions correct.\n", correct_answers, num_questions);

    if (correct_answers >= 7) {
        printf("Congratulations! You passed the quiz.\n");
    } else {
        printf("Sorry, you did not pass the quiz.\n");
    }

    return 0;
}