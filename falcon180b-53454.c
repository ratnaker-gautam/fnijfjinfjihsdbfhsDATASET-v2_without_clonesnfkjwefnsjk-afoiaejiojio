//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118

// Structure to hold information about each element
typedef struct {
    char name[50];
    char symbol[5];
    int atomic_number;
    int atomic_mass;
    char category[20];
} Element;

// Function to initialize the elements array
void init_elements(Element* elements) {
    int i;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].atomic_number = i + 1;
    }
}

// Function to print the periodic table
void print_periodic_table(Element* elements) {
    int i, j;
    printf("Periodic Table:\n");
    for (i = 0; i < NUM_ELEMENTS; i++) {
        printf("%-20s %-5s %d %d\n", elements[i].name, elements[i].symbol,
                elements[i].atomic_number, elements[i].atomic_mass);
    }
}

// Function to ask a quiz question
int ask_question(Element* elements) {
    int i = rand() % NUM_ELEMENTS;
    printf("What is the symbol for element %d?\n", elements[i].atomic_number);
    char answer[5];
    scanf("%s", answer);
    return strcmp(answer, elements[i].symbol);
}

// Function to run the quiz
void run_quiz(Element* elements) {
    int num_questions = 10;
    int correct_answers = 0;
    srand(time(NULL));
    printf("Welcome to the Periodic Table Quiz!\n");
    for (int i = 0; i < num_questions; i++) {
        int result = ask_question(elements);
        if (result == 0) {
            printf("Correct!\n");
            correct_answers++;
        } else {
            printf("Incorrect. The correct answer is %s.\n", elements[i].symbol);
        }
    }
    printf("You got %d out of %d questions correct.\n", correct_answers, num_questions);
}

int main() {
    Element elements[NUM_ELEMENTS];
    init_elements(elements);
    run_quiz(elements);
    return 0;
}