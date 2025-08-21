//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold information about each element
typedef struct {
    char symbol[3];       // Element symbol
    char name[30];        // Element name
    int atomicNumber;     // Atomic number
    double atomicWeight;  // Atomic weight
} Element;

// Function declarations
void displayElement(const Element *element);
void quizUser(const Element *elements, int numElements);
void printInstructions();

int main() {
    // Defining elements of Periodic Table (noble gases and first 10 elements in this case)
    Element elements[] = {
        {"H", "Hydrogen", 1, 1.008},
        {"He", "Helium", 2, 4.0026},
        {"Li", "Lithium", 3, 6.94},
        {"Be", "Beryllium", 4, 9.0122},
        {"B", "Boron", 5, 10.81},
        {"C", "Carbon", 6, 12.011},
        {"N", "Nitrogen", 7, 14.007},
        {"O", "Oxygen", 8, 15.999},
        {"F", "Fluorine", 9, 18.998},
        {"Ne", "Neon", 10, 20.180},
        {"Na", "Sodium", 11, 22.99},
        {"Mg", "Magnesium", 12, 24.305},
        {"Al", "Aluminum", 13, 26.982},
        {"Si", "Silicon", 14, 28.085},
        {"P", "Phosphorus", 15, 30.974},
        {"S", "Sulfur", 16, 32.06},
        {"Cl", "Chlorine", 17, 35.45},
        {"Ar", "Argon", 18, 39.948},
    };

    int numElements = sizeof(elements) / sizeof(Element);

    printInstructions();
    quizUser(elements, numElements); // Start the quiz

    return 0;
}

void printInstructions() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked to name elements based on their atomic number or symbol.\n");
    printf("Type 'exit' at any time to quit the quiz.\n");
    printf("Let’s see how many you can get right!\n\n");
}

void quizUser(const Element *elements, int numElements) {
    char input[100];
    char exitKeyword[] = "exit";

    while (1) {
        // Randomly select an element to quiz the user
        int randomIndex = rand() % numElements;
        Element currentElement = elements[randomIndex];

        // Prompt user with a question
        printf("What is the name of the element with symbol '%s'? ", currentElement.symbol);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        // Check for exit command
        if (strcasecmp(input, exitKeyword) == 0) {
            printf("Thanks for playing!\n");
            break;
        }

        // Check answer
        if (strcasecmp(input, currentElement.name) == 0) {
            printf("Correct! %s has the atomic number %d and atomic weight %.3f.\n\n", 
                   currentElement.name, currentElement.atomicNumber, currentElement.atomicWeight);
        } else {
            printf("Incorrect! The correct answer is: %s.\n\n", currentElement.name);
        }
    }
}

void displayElement(const Element *element) {
    printf("Element: %s (%s), Atomic Number: %d, Atomic Weight: %.3f\n", 
            element->name, element->symbol, element->atomicNumber, element->atomicWeight);
}