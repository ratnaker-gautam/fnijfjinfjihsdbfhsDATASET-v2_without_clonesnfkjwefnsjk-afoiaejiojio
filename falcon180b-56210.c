//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_ATTEMPTS 3
#define MAX_SCORE 118
#define MIN_SCORE 0

struct element {
    char name[20];
    char symbol[10];
    int atomic_number;
    char category[20];
};

void generate_quiz(struct element quiz[MAX_ELEMENTS]) {
    int i, j;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        quiz[i].name[0] = '\0';
        quiz[i].symbol[0] = '\0';
        quiz[i].atomic_number = 0;
        quiz[i].category[0] = '\0';
    }
    for (i = 0; i < MAX_ELEMENTS; i++) {
        do {
            j = rand() % MAX_ELEMENTS;
        } while (quiz[j].name[0]!= '\0');
        strcpy(quiz[i].name, quiz[j].name);
        strcpy(quiz[i].symbol, quiz[j].symbol);
        quiz[i].atomic_number = quiz[j].atomic_number;
        strcpy(quiz[i].category, quiz[j].category);
    }
}

void print_quiz(struct element quiz[MAX_ELEMENTS]) {
    int i, j;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        printf("Question %d:\n", i + 1);
        printf("Name: %s\n", quiz[i].name);
        printf("Symbol: %s\n", quiz[i].symbol);
        printf("Atomic Number: %d\n", quiz[i].atomic_number);
        printf("Category: %s\n\n", quiz[i].category);
    }
}

int main() {
    struct element quiz[MAX_ELEMENTS];
    generate_quiz(quiz);
    print_quiz(quiz);

    int i, j, score = 0;
    char input[20];
    for (i = 0; i < MAX_ELEMENTS; i++) {
        printf("Enter your answer for Question %d:\n", i + 1);
        scanf("%s", input);
        for (j = 0; j < MAX_ATTEMPTS; j++) {
            if (strcmp(input, quiz[i].name) == 0 || strcmp(input, quiz[i].symbol) == 0) {
                score++;
                break;
            }
        }
    }

    printf("\nYour final score is: %d out of %d\n", score, MAX_SCORE);

    return 0;
}