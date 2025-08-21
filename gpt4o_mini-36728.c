//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 20
#define MAX_NAME_LENGTH 30
#define MAX_QUIZ_QUESTIONS 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[3];
    int atomic_number;
} Element;

Element elements[MAX_ELEMENTS] = {
    {"Hydrogen", "H", 1},
    {"Helium", "He", 2},
    {"Lithium", "Li", 3},
    {"Beryllium", "Be", 4},
    {"Boron", "B", 5},
    {"Carbon", "C", 6},
    {"Nitrogen", "N", 7},
    {"Oxygen", "O", 8},
    {"Fluorine", "F", 9},
    {"Neon", "Ne", 10},
    {"Sodium", "Na", 11},
    {"Magnesium", "Mg", 12},
    {"Aluminum", "Al", 13},
    {"Silicon", "Si", 14},
    {"Phosphorus", "P", 15},
    {"Sulfur", "S", 16},
    {"Chlorine", "Cl", 17},
    {"Argon", "Ar", 18},
    {"Potassium", "K", 19},
    {"Calcium", "Ca", 20},
};

void shuffle(int *array, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void quiz() {
    int quiz_indices[MAX_QUIZ_QUESTIONS];
    int correct_answers = 0;
    int total_questions = MAX_QUIZ_QUESTIONS;

    // Generate random indices for the quiz
    int indices[MAX_ELEMENTS];
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        indices[i] = i;
    }
    shuffle(indices, MAX_ELEMENTS);

    // Select the first 5 unique questions
    for (int i = 0; i < total_questions; i++) {
        quiz_indices[i] = indices[i];
    }

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions about elements.\n", total_questions);

    for (int i = 0; i < total_questions; i++) {
        int index = quiz_indices[i];
        char answer[MAX_NAME_LENGTH];

        printf("\nQuestion %d: What is the symbol of %s? ", i + 1, elements[index].name);
        scanf("%s", answer);

        if (strcasecmp(answer, elements[index].symbol) == 0) {
            printf("Correct!\n");
            correct_answers++;
        } else {
            printf("Wrong! The correct answer is %s.\n", elements[index].symbol);
        }
    }

    printf("\nYou answered %d out of %d questions correctly!\n", correct_answers, total_questions);
}

int main() {
    srand(time(NULL));  // Seed for random number generation
    char play_again;

    do {
        quiz();
        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &play_again);
    } while (play_again == 'y' || play_again == 'Y');

    printf("Thank you for playing the Periodic Table Quiz!\n");
    return 0;
}