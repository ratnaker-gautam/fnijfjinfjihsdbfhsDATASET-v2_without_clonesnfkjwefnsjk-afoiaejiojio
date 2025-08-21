//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118

// Struct to hold element information
typedef struct {
    char symbol[3];
    char name[20];
    int atomicNumber;
    float atomicWeight;
} Element;

// Function prototypes
void initializePeriodicTable(Element elements[]);
void displayElement(Element element);
void quizUser(Element elements[], int numElements);
int getRandomElementIndex(int maxIndex);

int main() {
    Element periodicTable[MAX_ELEMENTS];
    initializePeriodicTable(periodicTable);
    quizUser(periodicTable, MAX_ELEMENTS);
    return 0;
}

// Initialize the periodic table with elements and their details
void initializePeriodicTable(Element elements[]) {
    // Sample data for the first 20 elements as a startup
    const char *names[] = {
        "Hydrogen", "Helium", "Lithium", "Beryllium", "Boron", "Carbon",
        "Nitrogen", "Oxygen", "Fluorine", "Neon", "Sodium", "Magnesium",
        "Aluminum", "Silicon", "Phosphorus", "Sulfur", "Chlorine", "Argon",
        "Potassium", "Calcium"
    };
    const char *symbols[] = {
        "H", "He", "Li", "Be", "B", "C", "N", "O", 
        "F", "Ne", "Na", "Mg", "Al", "Si", "P", 
        "S", "Cl", "Ar", "K", "Ca"
    };
    const float weights[] = {
        1.008, 4.0026, 6.94, 9.0122, 10.81, 12.011, 14.007, 15.999,
        18.998, 20.180, 22.990, 24.305, 26.982, 28.085, 30.973,
        32.06, 35.45, 39.948, 39.098, 40.078
    };

    for (int i = 0; i < 20; i++) {
        strcpy(elements[i].name, names[i]);
        strcpy(elements[i].symbol, symbols[i]);
        elements[i].atomicNumber = i + 1;
        elements[i].atomicWeight = weights[i];
    }
}

// Function to display an element's information
void displayElement(Element element) {
    printf("Element: %s\n", element.name);
    printf("Symbol: %s\n", element.symbol);
    printf("Atomic Number: %d\n", element.atomicNumber);
    printf("Atomic Weight: %.3f\n", element.atomicWeight);
}

// Function to conduct the quiz with the user
void quizUser(Element elements[], int numElements) {
    int score = 0;
    int totalQuestions = 5;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions about elements.\n", totalQuestions);
    printf("Type your answer and press enter.\n\n");

    for (int i = 0; i < totalQuestions; i++) {
        int index = getRandomElementIndex(numElements);
        Element selectedElement = elements[index];
        
        printf("Question %d: What is the symbol of the element with atomic number %d? ", 
                i + 1, selectedElement.atomicNumber);
        
        char answer[3];
        scanf("%2s", answer);

        if (strcmp(answer, selectedElement.symbol) == 0) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Incorrect! The correct answer is: %s.\n\n", selectedElement.symbol);
        }
    }

    printf("Your score: %d out of %d\n", score, totalQuestions);
    printf("Thank you for playing the Periodic Table Quiz!\n");
}

// Function to get a random element index
int getRandomElementIndex(int maxIndex) {
    return rand() % maxIndex; // Random index within the range of elements
}