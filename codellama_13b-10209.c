//Code Llama-13B DATASET v1.0 Category: Periodic Table Quiz ; Style: innovative
// Periodic Table Quiz
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 118
#define MAX_QUESTIONS 10

// Element structure
struct element {
    char symbol[3];
    char name[20];
    int atomic_number;
    int group;
    int period;
};

// Create element array
struct element elements[MAX_ELEMENTS];

// Fill element array with data
void fill_elements() {
    // Add elements to array
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        // Initialize element symbol and name
        elements[i].symbol[0] = '\0';
        elements[i].name[0] = '\0';
        // Fill element data
        elements[i].atomic_number = rand() % 100 + 1;
        elements[i].group = rand() % 18 + 1;
        elements[i].period = rand() % 7 + 1;
    }
}

// Generate questions
void generate_questions(int num_questions) {
    // Initialize question number
    int question_number = 1;
    // Loop until all questions have been asked
    while (question_number <= num_questions) {
        // Generate random element index
        int element_index = rand() % MAX_ELEMENTS;
        // Get element data
        char element_symbol[3];
        char element_name[20];
        int element_atomic_number;
        int element_group;
        int element_period;
        strcpy(element_symbol, elements[element_index].symbol);
        strcpy(element_name, elements[element_index].name);
        element_atomic_number = elements[element_index].atomic_number;
        element_group = elements[element_index].group;
        element_period = elements[element_index].period;
        // Print question
        printf("Question %d: What is the name of the element with the atomic number %d and the group %d in period %d?\n", question_number, element_atomic_number, element_group, element_period);
        // Get answer
        char answer[20];
        scanf("%s", answer);
        // Check answer
        if (strcmp(answer, element_name) == 0) {
            printf("Correct!\n");
        } else {
            printf("Incorrect. The correct answer is %s.\n", element_name);
        }
        // Increment question number
        question_number++;
    }
}

// Main function
int main() {
    // Seed random number generator
    srand(time(NULL));
    // Fill element array with data
    fill_elements();
    // Generate questions
    generate_questions(MAX_QUESTIONS);
    return 0;
}