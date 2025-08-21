//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_ELEMENTS 10

// Define a structure for each element
typedef struct {
    char name[20];
    char symbol[3];
    int atomic_number;
} Element;

// List of some elements in the Periodic Table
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

// Function prototypes
void shuffle_elements(Element *array, size_t n);
void display_elements();
int quiz_user();
void display_quiz_results(int score, int total_questions);

int main() {
    srand(time(NULL)); // Seed for random number generation
    
    printf("Welcome to the Paranoid Periodic Table Quiz!\n\n");

    int score = quiz_user();
    
    printf("\nThe quiz is over! You can now stop sweating. Relax!\n");
    display_quiz_results(score, NUM_ELEMENTS);
    
    return 0;
}

// Shuffle the elements array to randomize questions
void shuffle_elements(Element *array, size_t n) {
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = rand() % (i + 1);
        Element temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

// Display all elements - for debugging or development
void display_elements() {
    printf("Elements in the periodic table:\n");
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printf("Element: %s, Symbol: %s, Atomic Number: %d\n", elements[i].name, elements[i].symbol, elements[i].atomic_number);
    }
}

// Quiz the user about periodic table elements
int quiz_user() {
    int score = 0;
    shuffle_elements(elements, NUM_ELEMENTS); // Shuffle the elements

    for (int i = 0; i < NUM_ELEMENTS; i++) {
        char answer[3];
        printf("Question %d: What is the symbol for %s?\n", i + 1, elements[i].name);
        printf("Your answer: ");
        scanf("%s", answer);

        // Check user input
        if (strcmp(answer, elements[i].symbol) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect! The right answer was: %s\n", elements[i].symbol);
        }
        printf("You might want to prepare better next time...\n\n");
    }
    
    return score;
}

// Display the quiz results
void display_quiz_results(int score, int total_questions) {
    printf("You scored %d out of %d questions.\n", score, total_questions);
    if (score == total_questions) {
        printf("Incredible! One could sense you have dealings with elements...\n");
    } else if (score >= total_questions / 2) {
        printf("Not bad, but I still wouldn't fully trust you around the elements.\n");
    } else {
        printf("Uh oh! It seems like the elements are keeping secrets from you!\n");
    }
}