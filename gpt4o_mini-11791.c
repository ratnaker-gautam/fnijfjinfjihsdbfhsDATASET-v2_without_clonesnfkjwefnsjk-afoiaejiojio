//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_LENGTH 100

typedef struct {
    char element[MAX_LENGTH];
    char symbol[MAX_LENGTH];
} Element;

Element elements[MAX_QUESTIONS] = {
    {"Hydrogen", "H"},
    {"Helium", "He"},
    {"Lithium", "Li"},
    {"Beryllium", "Be"},
    {"Boron", "B"},
    {"Carbon", "C"},
    {"Nitrogen", "N"},
    {"Oxygen", "O"},
    {"Fluorine", "F"},
    {"Neon", "Ne"}
};

int askQuestion(int questionIndex) {
    char answer[MAX_LENGTH];
    printf("What is the symbol for %s? ", elements[questionIndex].element);
    fgets(answer, sizeof(answer), stdin);
    answer[strcspn(answer, "\n")] = 0;  // Remove newline character

    if (strcmp(answer, elements[questionIndex].symbol) == 0) {
        printf("Correct!\n");
        return 1;  // Return 1 for correct answer
    } else {
        printf("Incorrect! The correct answer is %s.\n", elements[questionIndex].symbol);
        return 0;  // Return 0 for incorrect answer
    }
}

void displayScore(int score) {
    printf("Your final score is: %d out of %d\n", score, MAX_QUESTIONS);
}

int main() {
    int score = 0;
    int i;
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked the symbols for 10 different elements.\n");
    printf("Let's get started!\n\n");

    for (i = 0; i < MAX_QUESTIONS; i++) {
        score += askQuestion(i);
        printf("\n");
    }

    displayScore(score);
    printf("Thank you for playing!\n");
    return 0;
}