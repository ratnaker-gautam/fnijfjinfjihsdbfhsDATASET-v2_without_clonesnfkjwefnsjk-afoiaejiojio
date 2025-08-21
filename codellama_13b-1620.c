//Code Llama-13B DATASET v1.0 Category: Periodic Table Quiz ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_QUESTIONS 10

// Struct for an element
typedef struct {
    char symbol[3];
    char name[20];
    int atomic_number;
    int group;
    int period;
    char block[20];
    char family[20];
    char color[20];
} element_t;

// Array of elements
element_t elements[MAX_ELEMENTS] = {
    {"H", "Hydrogen", 1, 1, 1, "Nonmetal", "Alkali Metal", "Colorless"},
    {"He", "Helium", 2, 18, 1, "Noble Gas", "Noble Gas", "Colorless"},
    {"Li", "Lithium", 3, 1, 2, "Alkali Metal", "Alkali Metal", "Silver"},
    {"Be", "Beryllium", 4, 2, 2, "Alkaline Earth Metal", "Alkaline Earth Metal", "White"},
    {"B", "Boron", 5, 13, 2, "Metalloid", "Pnictogen", "Black"},
    {"C", "Carbon", 6, 14, 2, "Nonmetal", "Carbon Group", "Black"},
    {"N", "Nitrogen", 7, 15, 2, "Nonmetal", "Nitrogen Group", "Colorless"},
    {"O", "Oxygen", 8, 16, 2, "Nonmetal", "Oxygen Group", "Colorless"},
    {"F", "Fluorine", 9, 17, 2, "Halogen", "Halogens", "Colorless"},
    {"Ne", "Neon", 10, 18, 2, "Noble Gas", "Noble Gas", "Colorless"},
    // ...
};

// Function to shuffle the elements
void shuffle(element_t *elements, int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        element_t temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

// Function to display a question
void display_question(element_t element) {
    printf("%s - %s\n", element.symbol, element.name);
}

// Function to display the answer
void display_answer(element_t element) {
    printf("Answer: %s\n", element.symbol);
}

// Function to check the answer
int check_answer(element_t element, char *answer) {
    return strcmp(element.symbol, answer) == 0;
}

// Main function
int main() {
    // Shuffle the elements
    shuffle(elements, MAX_ELEMENTS);

    // Set the seed for the random number generator
    srand(time(NULL));

    // Ask the questions
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        element_t element = elements[i];
        display_question(element);
        char answer[3];
        scanf("%s", answer);
        if (check_answer(element, answer)) {
            display_answer(element);
        } else {
            printf("Incorrect answer\n");
        }
    }

    return 0;
}