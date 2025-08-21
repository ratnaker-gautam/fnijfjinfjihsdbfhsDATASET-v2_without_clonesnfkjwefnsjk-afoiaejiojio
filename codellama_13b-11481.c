//Code Llama-13B DATASET v1.0 Category: Periodic Table Quiz ; Style: Claude Shannon
/*
 * C Periodic Table Quiz
 * A quiz program that generates a unique periodic table and asks the user to identify the elements.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of elements in the periodic table
#define NUM_ELEMENTS 118

// Define the number of questions in the quiz
#define NUM_QUESTIONS 10

// Define the element structure
struct element {
    char name[30];
    char symbol[10];
    int atomic_number;
    int group;
    int period;
};

// Define the quiz structure
struct quiz {
    struct element elements[NUM_ELEMENTS];
    int num_elements;
    int num_questions;
};

// Function to generate a random integer between min and max
int randint(int min, int max) {
    return min + (rand() % (max - min + 1));
}

// Function to generate a random element
struct element generate_element() {
    int atomic_number = randint(1, 118);
    int group = randint(1, 18);
    int period = randint(1, 7);

    struct element element;
    sprintf(element.name, "Element %d", atomic_number);
    sprintf(element.symbol, "E%d", atomic_number);
    element.atomic_number = atomic_number;
    element.group = group;
    element.period = period;

    return element;
}

// Function to print the periodic table
void print_periodic_table(struct quiz *quiz) {
    for (int i = 0; i < quiz->num_elements; i++) {
        printf("%s (%s) - Group: %d, Period: %d\n", quiz->elements[i].name, quiz->elements[i].symbol, quiz->elements[i].group, quiz->elements[i].period);
    }
}

// Function to ask the user to identify the elements
void ask_questions(struct quiz *quiz) {
    for (int i = 0; i < quiz->num_questions; i++) {
        int element_index = randint(0, quiz->num_elements - 1);
        printf("What is the name of element %d? ", quiz->elements[element_index].atomic_number);
        fflush(stdout);

        char answer[30];
        scanf("%s", answer);

        if (strcmp(quiz->elements[element_index].name, answer) == 0) {
            printf("Correct!\n");
        } else {
            printf("Incorrect, the correct answer is %s\n", quiz->elements[element_index].name);
        }
    }
}

// Main function
int main() {
    // Initialize the quiz
    struct quiz quiz;
    quiz.num_elements = NUM_ELEMENTS;
    quiz.num_questions = NUM_QUESTIONS;

    // Generate the elements
    for (int i = 0; i < quiz.num_elements; i++) {
        quiz.elements[i] = generate_element();
    }

    // Print the periodic table
    print_periodic_table(&quiz);

    // Ask the user to identify the elements
    ask_questions(&quiz);

    return 0;
}