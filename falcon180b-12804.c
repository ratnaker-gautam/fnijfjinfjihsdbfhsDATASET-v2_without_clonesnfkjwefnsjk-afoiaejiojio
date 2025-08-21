//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118 // Number of elements in the periodic table
#define MAX_ATTEMPTS 5 // Maximum number of attempts for each question
#define CORRECT_SCORE 1 // Score for a correct answer
#define INCORRECT_SCORE 0 // Score for an incorrect answer

// Structure to hold information about each element
typedef struct {
    char symbol[3]; // Element symbol (e.g. "H" for hydrogen)
    char name; // Element name (e.g. "Hydrogen")
    int atomicNumber; // Atomic number of the element
} Element;

// Function prototypes
void generateQuestions(Element questions[]);
int askQuestion(Element question);
void printScore(int score);

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    Element questions[MAX_ELEMENTS];
    generateQuestions(questions);

    int score = 0;
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        score += askQuestion(questions[i]);
    }

    printScore(score);

    return 0;
}

// Generates random questions about the elements in the periodic table
void generateQuestions(Element questions[]) {
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        questions[i].symbol[0] = 'A' + i; // Set the element symbol to a capital letter (A for hydrogen, B for helium, etc.)
        questions[i].symbol[1] = '\0'; // Null-terminate the element symbol string
        questions[i].name = 'A' + i; // Set the element name to a capital letter (A for hydrogen, B for helium, etc.)
        questions[i].atomicNumber = i + 1; // Set the atomic number of the element (1 for hydrogen, 2 for helium, etc.)
    }
}

// Asks a question about a given element and returns the user's score
int askQuestion(Element question) {
    int score = 0;
    char input[4];
    int attempts = 0;

    printf("What is the symbol for %s? ", question.name);
    while (attempts < MAX_ATTEMPTS) {
        scanf("%s", input);
        if (strcmp(input, question.symbol) == 0) {
            score = CORRECT_SCORE;
            break;
        } else {
            printf("Incorrect. Try again.\n");
        }
        attempts++;
    }

    if (score == 0) {
        printf("The correct answer is %s.\n", question.symbol);
    }

    return score;
}

// Prints the user's score
void printScore(int score) {
    if (score == 0) {
        printf("You got 0 out of %d questions correct.\n", MAX_ELEMENTS);
    } else {
        printf("You got %d out of %d questions correct.\n", score, MAX_ELEMENTS);
    }
}