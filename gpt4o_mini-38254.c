//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118

typedef struct {
    char name[30];
    char symbol[3];
    int atomicNumber;
} Element;

void initializeElements(Element elements[]) {
    // Initialize Periodic Table elements
    strcpy(elements[0].name, "Hydrogen"); strcpy(elements[0].symbol, "H"); elements[0].atomicNumber = 1;
    strcpy(elements[1].name, "Helium"); strcpy(elements[1].symbol, "He"); elements[1].atomicNumber = 2;
    strcpy(elements[2].name, "Lithium"); strcpy(elements[2].symbol, "Li"); elements[2].atomicNumber = 3;
    // Continue initializing other elements...
    // Note: This is a shortened example for demonstration purposes.
    strcpy(elements[3].name, "Beryllium"); strcpy(elements[3].symbol, "Be"); elements[3].atomicNumber = 4;
    // Add remaining elements.
}

void startQuiz(Element elements[]) {
    int score = 0;
    char answer[3];
    int randomIndex;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked about the symbols of various elements.\n");
    printf("Type 'exit' to quit the quiz.\n\n");

    for (int i = 0; i < 10; i++) { // Limited to 10 questions
        randomIndex = rand() % 4; // Adjust based on the number of elements initialized
        printf("What is the symbol for %s? ", elements[randomIndex].name);
        scanf("%s", answer);

        // Exit command
        if (strcmp(answer, "exit") == 0) {
            printf("You exited the quiz. Your score: %d\n", score);
            return;
        }

        if (strcmp(answer, elements[randomIndex].symbol) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect! The correct answer is %s.\n", elements[randomIndex].symbol);
        }
    }

    printf("Quiz completed! Your total score: %d out of 10\n", score);
}

int main() {
    Element elements[MAX_ELEMENTS];

    srand(time(NULL)); // Seed for random number generation
    initializeElements(elements);
    startQuiz(elements);

    return 0;
}