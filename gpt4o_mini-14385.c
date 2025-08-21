//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118

// Structure to hold element data
typedef struct {
    char symbol[3];
    char name[30];
    int atomicNumber;
} Element;

// Global array of elements
Element elements[MAX_ELEMENTS];

// Function to initialize the elements
void initElements() {
    // Sample elements initialization
    strcpy(elements[0].name, "Hydrogen");   elements[0].symbol[0] = 'H'; elements[0].symbol[1] = '\0'; elements[0].atomicNumber = 1;
    strcpy(elements[1].name, "Helium");     elements[1].symbol[0] = 'He'; elements[1].symbol[1] = '\0'; elements[1].atomicNumber = 2;
    strcpy(elements[2].name, "Lithium");    elements[2].symbol[0] = 'Li'; elements[2].symbol[1] = '\0'; elements[2].atomicNumber = 3;
    // ... Add all elements up to 118 ...
    strcpy(elements[117].name, "Oganesson"); elements[117].symbol[0] = 'Og'; elements[117].symbol[1] = '\0'; elements[117].atomicNumber = 118;
}

// Function to display the quiz instructions
void displayInstructions() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked to identify the element based on its atomic number.\n");
    printf("Type the name of the element, and hit Enter.\n");
    printf("Let's test your knowledge. Good luck!\n\n");
}

// Function to conduct the quiz
void conductQuiz(int numQuestions) {
    int score = 0;
    for (int i = 0; i < numQuestions; i++) {
        int randomIndex = rand() % MAX_ELEMENTS;
        Element elem = elements[randomIndex];
        
        printf("Question %d: What is the name of the element with atomic number %d?\n", i + 1, elem.atomicNumber);
        
        char answer[30];
        printf("Your answer: ");
        fgets(answer, sizeof(answer), stdin);
        answer[strcspn(answer, "\n")] = 0;  // Remove trailing newline

        // Check answer
        if (strcasecmp(answer, elem.name) == 0) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Incorrect! The correct answer is %s.\n\n", elem.name);
        }
    }
    printf("You scored %d out of %d.\n", score, numQuestions);
}

// Entry point of the program
int main() {
    srand(time(NULL)); // Seed for random number generation
    initElements(); // Initialize elements
    displayInstructions(); // Show instructions

    int numQuestions = 10; // Set number of questions
    conductQuiz(numQuestions); // Start the quiz

    printf("Thank you for playing the Periodic Table Quiz!\n");
    return 0;
}