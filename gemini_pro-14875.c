//GEMINI-pro DATASET v1.0 Category: Periodic Table Quiz ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of elements in the periodic table
#define NUM_ELEMENTS 118

// Define the structure of an element
typedef struct {
    int atomic_number;
    char *name;
    char *symbol;
    double atomic_weight;
    int group;
    int period;
} element;

// Create an array of elements
element elements[NUM_ELEMENTS];

// Initialize the array of elements
void initialize_elements() {
    // Element 1: Hydrogen
    elements[0].atomic_number = 1;
    elements[0].name = "Hydrogen";
    elements[0].symbol = "H";
    elements[0].atomic_weight = 1.00794;
    elements[0].group = 1;
    elements[0].period = 1;

    // Element 2: Helium
    elements[1].atomic_number = 2;
    elements[1].name = "Helium";
    elements[1].symbol = "He";
    elements[1].atomic_weight = 4.002602;
    elements[1].group = 18;
    elements[1].period = 1;

    // ...

    // Element 118: Oganesson
    elements[117].atomic_number = 118;
    elements[117].name = "Oganesson";
    elements[117].symbol = "Og";
    elements[117].atomic_weight = 294;
    elements[117].group = 18;
    elements[117].period = 7;
}

// Print the periodic table
void print_periodic_table() {
    // Print the header
    printf("%-5s %-15s %-3s %-8s %-5s %-5s\n", "Number", "Name", "Symbol", "Atomic Weight", "Group", "Period");

    // Print the elements
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printf("%-5d %-15s %-3s %-8.3f %-5d %-5d\n", elements[i].atomic_number, elements[i].name, elements[i].symbol, elements[i].atomic_weight, elements[i].group, elements[i].period);
    }
}

// Get a random element from the periodic table
element get_random_element() {
    // Generate a random index
    int index = rand() % NUM_ELEMENTS;

    // Return the element at the random index
    return elements[index];
}

// Play a game of periodic table quiz
void play_periodic_table_quiz() {
    // Get a random element
    element element = get_random_element();

    // Ask the user to guess the element
    char guess[100];
    printf("Guess the element: ");
    scanf("%s", guess);

    // Check if the guess is correct
    if (strcmp(guess, element.name) == 0) {
        printf("Correct!\n");
    } else {
        printf("Incorrect. The correct answer is %s.\n", element.name);
    }
}

// Main function
int main() {
    // Initialize the array of elements
    initialize_elements();

    // Print the periodic table
    print_periodic_table();

    // Play a game of periodic table quiz
    play_periodic_table_quiz();

    return 0;
}