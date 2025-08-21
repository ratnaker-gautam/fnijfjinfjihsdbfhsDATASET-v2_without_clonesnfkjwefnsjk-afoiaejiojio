//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_QUESTION_LENGTH 256

typedef struct {
    char name[30];
    char symbol[3];
    int atomic_number;
} Element;

Element periodic_table[MAX_ELEMENTS] = {
    {"Hydrogen", "H", 1}, {"Helium", "He", 2}, {"Lithium", "Li", 3}, {"Beryllium", "Be", 4},
    {"Boron", "B", 5}, {"Carbon", "C", 6}, {"Nitrogen", "N", 7}, {"Oxygen", "O", 8},
    {"Fluorine", "F", 9}, {"Neon", "Ne", 10}, {"Sodium", "Na", 11}, {"Magnesium", "Mg", 12},
    {"Aluminum", "Al", 13}, {"Silicon", "Si", 14}, {"Phosphorus", "P", 15}, {"Sulfur", "S", 16},
    {"Chlorine", "Cl", 17}, {"Argon", "Ar", 18}, {"Potassium", "K", 19}, {"Calcium", "Ca", 20},
    //... add the rest of the elements here for maximum 118
};

void display_intro() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked a series of questions about elements in the periodic table.\n");
    printf("Try to answer as many as you can!\n\n");
}

void shuffle_elements(int *indices) {
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        indices[i] = i;
    }
    
    for (int i = MAX_ELEMENTS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }
}

void ask_question(int atomic_number) {
    printf("What is the symbol for the element with atomic number %d?\n", atomic_number);
}

int main() {
    int indices[MAX_ELEMENTS];
    int score = 0;
    int total_questions = 5; // Total questions to ask
    srand(time(NULL));

    display_intro();
    
    shuffle_elements(indices);
    
    for (int i = 0; i < total_questions; i++) {
        int atomic_index = indices[i];
        ask_question(periodic_table[atomic_index].atomic_number);
        
        char answer[3];
        printf("Your answer: ");
        fgets(answer, sizeof(answer), stdin);
        answer[strcspn(answer, "\n")] = 0; // Remove newline character
        
        if (strcasecmp(answer, periodic_table[atomic_index].symbol) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer is: %s\n", periodic_table[atomic_index].symbol);
        }
        
        printf("\n");
    }
    
    printf("Your total score: %d out of %d\n", score, total_questions);
    
    return 0;
}