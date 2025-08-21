//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char symbol[3];
    char name[20];
    int atomic_number;
} Element;

Element periodic_table[] = {
    {"H", "Hydrogen", 1},
    {"He", "Helium", 2},
    {"Li", "Lithium", 3},
    {"Be", "Beryllium", 4},
    {"B", "Boron", 5},
    {"C", "Carbon", 6},
    {"N", "Nitrogen", 7},
    {"O", "Oxygen", 8},
    {"F", "Fluorine", 9},
    {"Ne", "Neon", 10},
    {"Na", "Sodium", 11},
    {"Mg", "Magnesium", 12},
    {"Al", "Aluminum", 13},
    {"Si", "Silicon", 14},
    {"P", "Phosphorus", 15},
    {"S", "Sulfur", 16},
    {"Cl", "Chlorine", 17},
    {"Ar", "Argon", 18},
    {"K", "Potassium", 19},
    {"Ca", "Calcium", 20},
    // Add more elements as needed
};

int num_elements = sizeof(periodic_table) / sizeof(Element);

void display_instructions() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Test your knowledge of the elements!\n");
    printf("You will be asked questions about the element's symbol, name, and atomic number.\n");
    printf("Answer the questions as best as you can. Let's see how much you know!\n");
    printf("Good luck!\n\n");
}

void ask_question(int question_type) {
    int random_index = rand() % num_elements;
    Element element = periodic_table[random_index];

    if (question_type == 0) {
        // Question about symbol
        printf("What is the symbol of %s? ", element.name);
    } else if (question_type == 1) {
        // Question about name
        printf("What is the name of the element with symbol %s? ", element.symbol);
    } else {
        // Question about atomic number
        printf("What is the atomic number of %s? ", element.name);
    }

    // Get user answer
    char user_answer[20];
    fgets(user_answer, sizeof(user_answer), stdin);
    user_answer[strcspn(user_answer, "\n")] = 0; // Remove newline character

    // Check answer
    int correct = 0;
    if (question_type == 0 && strcmp(user_answer, element.symbol) == 0) {
        correct = 1;
    } else if (question_type == 1 && strcmp(user_answer, element.name) == 0) {
        correct = 1;
    } else if (question_type == 2 && atoi(user_answer) == element.atomic_number) {
        correct = 1;
    }

    // Display result
    if (correct) {
        printf("Correct! Good job!\n\n");
    } else {
        printf("Incorrect! The correct answer is: ");
        if (question_type == 0) {
            printf("%s.\n\n", element.symbol);
        } else if (question_type == 1) {
            printf("%s.\n\n", element.name);
        } else {
            printf("%d.\n\n", element.atomic_number);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    display_instructions();

    int rounds = 5; // Set the number of rounds
    for (int i = 0; i < rounds; i++) {
        int question_type = rand() % 3; // Randomly select type of question
        ask_question(question_type);
    }

    printf("Thank you for playing the Periodic Table Quiz!\n");
    printf("Keep exploring the wonders of chemistry!\n");
    
    return 0;
}