//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118 // Number of elements in the periodic table

// Structure to represent an element in the periodic table
typedef struct {
    char name[10]; // Name of the element
    int atomic_number; // Atomic number of the element
    char symbol[3]; // Symbol of the element
} element;

// Function to initialize the periodic table with all the elements
void init_periodic_table(element *periodic_table) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        periodic_table[i].atomic_number = i + 1;
        strcpy(periodic_table[i].name, "Element ");
        strcpy(periodic_table[i].symbol, "E ");
    }
}

// Function to generate a random index within the range [0, n-1]
int rand_index(int n) {
    return rand() % n;
}

// Function to print the periodic table
void print_periodic_table(element *periodic_table) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        printf("%-10s %-10d %-3s\n", periodic_table[i].name, periodic_table[i].atomic_number, periodic_table[i].symbol);
    }
}

// Function to ask a question about an element in the periodic table
int ask_question(element *periodic_table) {
    int index = rand_index(MAX_ELEMENTS);
    printf("What is the atomic number of %s? ", periodic_table[index].name);
    int answer;
    scanf("%d", &answer);
    return (answer == periodic_table[index].atomic_number);
}

// Function to run the quiz
void run_quiz(element *periodic_table) {
    int num_questions = 10;
    int num_correct = 0;
    srand(time(NULL)); // Seed the random number generator with the current time

    while (num_questions > 0) {
        if (ask_question(periodic_table)) {
            num_correct++;
        }
        num_questions--;
    }

    printf("You got %d out of %d questions correct.\n", num_correct, num_questions);
}

int main() {
    element periodic_table[MAX_ELEMENTS];
    init_periodic_table(periodic_table);
    run_quiz(periodic_table);
    return 0;
}