//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_QUESTIONS 10

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    char category[20];
};

void shuffle_array(char arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void print_element(struct element e) {
    printf("%-3s %-20s %-6d %-20s\n", e.symbol, e.name, e.atomic_number, e.category);
}

int main() {
    struct element elements[NUM_ELEMENTS];
    char questions[MAX_QUESTIONS][50];
    int num_questions;
    int i, j;
    int score = 0;
    int user_score = 0;
    char choice;

    // Initialize elements array
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].symbol[0] = 'A' + i;
        elements[i].symbol[1] = '\0';
        elements[i].atomic_number = i + 1;
        if (i < 10) {
            elements[i].category[0] = '0';
        }
        sprintf(elements[i].category, "%d", i / 10 + 1);
    }

    // Shuffle elements array
    shuffle_array(elements, NUM_ELEMENTS);

    // Generate quiz questions
    num_questions = rand() % MAX_QUESTIONS + 1;
    for (i = 0; i < num_questions; i++) {
        j = rand() % NUM_ELEMENTS;
        sprintf(questions[i], "What is the symbol for element %d? ", elements[j].atomic_number);
    }

    // Start quiz
    for (i = 0; i < num_questions; i++) {
        printf("%s\n", questions[i]);
        scanf(" %c", &choice);
        if (choice == elements[i].symbol[0]) {
            score++;
        }
    }

    // Print results
    printf("\nYou got %d out of %d questions correct.\n", score, num_questions);

    return 0;
}