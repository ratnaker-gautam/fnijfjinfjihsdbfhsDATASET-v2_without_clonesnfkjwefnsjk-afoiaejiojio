//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 20

typedef struct {
    char name[20];
    char symbol[3];
    int atomic_number;
} Element;

void display_elements(Element elements[], int count) {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Here are some elements:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (%s)\n", elements[i].atomic_number, elements[i].name, elements[i].symbol);
    }
    printf("\n");
}

int check_answer(int atomic_no, char *user_symbol, Element elements[], int count) {
    for (int i = 0; i < count; i++) {
        if (elements[i].atomic_number == atomic_no) {
            return strcmp(elements[i].symbol, user_symbol) == 0;
        }
    }
    return 0;
}

void start_quiz(Element elements[], int count) {
    int score = 0;
    for (int i = 0; i < count; i++) {
        int atomic_no = elements[i].atomic_number;
        char user_input[3];

        printf("What is the symbol of the element with atomic number %d? ", atomic_no);
        scanf("%s", user_input);

        if (check_answer(atomic_no, user_input, elements, count)) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Wrong! The correct symbol is %s.\n\n", elements[i].symbol);
        }
    }
    printf("Your final score is: %d out of %d\n", score, count);
}

int main() {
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
        {"Calcium", "Ca", 20}
    };

    display_elements(elements, MAX_ELEMENTS);
    start_quiz(elements, MAX_ELEMENTS);

    return 0;
}