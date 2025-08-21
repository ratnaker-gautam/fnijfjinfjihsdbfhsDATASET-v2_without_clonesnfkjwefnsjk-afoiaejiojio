//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_ELEMENTS 10

typedef struct {
    char name[30];
    char symbol[3];
    int atomic_number;
} Element;

Element elements[NUM_ELEMENTS] = {
    {"Hydrogen", "H", 1},
    {"Helium", "He", 2},
    {"Lithium", "Li", 3},
    {"Beryllium", "Be", 4},
    {"Boron", "B", 5},
    {"Carbon", "C", 6},
    {"Nitrogen", "N", 7},
    {"Oxygen", "O", 8},
    {"Fluorine", "F", 9},
    {"Neon", "Ne", 10}
};

void shuffle_elements(Element* elements, int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

void conduct_quiz() {
    int score = 0;
    int answer;
    int total_questions = 5;
    int asked_questions[NUM_ELEMENTS] = {0};

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions.\n", total_questions);
    
    shuffle_elements(elements, NUM_ELEMENTS);
    
    for (int i = 0; i < total_questions; i++) {
        int index;
        do {
            index = rand() % NUM_ELEMENTS;
        } while (asked_questions[index]);
        asked_questions[index] = 1;

        printf("\nQuestion %d: What is the atomic number of %s?\n", i + 1, elements[index].name);
        printf("Your answer: ");
        scanf("%d", &answer);

        if (answer == elements[index].atomic_number) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer is %d.\n", elements[index].atomic_number);
        }
    }

    float percentage = ((float)score / total_questions) * 100;
    printf("\nQuiz finished! Your score: %d/%d (%.2f%%)\n", score, total_questions, percentage);

    printf("\nThank you for playing!\n");
}

int main() {
    conduct_quiz();
    return 0;
}