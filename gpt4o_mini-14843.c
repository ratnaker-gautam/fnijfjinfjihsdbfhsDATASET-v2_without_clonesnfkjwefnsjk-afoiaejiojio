//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure to hold element information
typedef struct {
    char name[20];
    char symbol[3];
    int atomicNumber;
} Element;

// Function to convert strings to uppercase
void toUpperCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to check the user's answer
int checkAnswer(char* userAnswer, char* correctAnswer) {
    toUpperCase(userAnswer);
    toUpperCase(correctAnswer);
    return strcmp(userAnswer, correctAnswer) == 0;
}

// Function to display the quiz
void takeQuiz(Element elements[], int numElements) {
    char userAnswer[20];
    int score = 0;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be quizzed on the elements.\n");
    printf("Type 'exit' to quit anytime.\n");

    for (int i = 0; i < numElements; i++) {
        printf("\nWhat is the name of the element with atomic number %d?\n", elements[i].atomicNumber);
        printf("Your answer: ");
        fgets(userAnswer, sizeof(userAnswer), stdin);
        userAnswer[strcspn(userAnswer, "\n")] = 0; // Remove newline character

        if (strcmp(userAnswer, "exit") == 0) {
            printf("Thank you for playing!\n");
            return;
        }

        if (checkAnswer(userAnswer, elements[i].name)) {
            score++;
            printf("Correct!\n");
        } else {
            printf("Wrong! The correct answer is %s.\n", elements[i].name);
        }
    }

    printf("\nYour total score: %d/%d\n", score, numElements);
}

// Main function
int main() {
    int numElements = 5; // We want to quiz on 5 elements
    Element elements[] = {
        {"Hydrogen", "H", 1},
        {"Helium", "He", 2},
        {"Lithium", "Li", 3},
        {"Beryllium", "Be", 4},
        {"Boron", "B", 5}
    };

    // Start the quiz
    takeQuiz(elements, numElements);

    return 0;
}