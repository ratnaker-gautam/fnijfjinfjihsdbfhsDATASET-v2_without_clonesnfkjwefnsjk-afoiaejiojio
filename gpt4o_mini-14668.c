//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>

#define MAX_ELEMENTS 10
#define MAX_LENGTH 50

typedef struct {
    char symbol[MAX_LENGTH];
    char name[MAX_LENGTH];
    int atomicNumber;
} Element;

Element elements[MAX_ELEMENTS] = {
    {"H", "Hydrogen", 1},
    {"He", "Helium", 2},
    {"Li", "Lithium", 3},
    {"Be", "Beryllium", 4},
    {"B", "Boron", 5},
    {"C", "Carbon", 6},
    {"N", "Nitrogen", 7},
    {"O", "Oxygen", 8},
    {"F", "Fluorine", 9},
    {"Ne", "Neon", 10}
};

void printInstructions() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be quizzed on the elements. For each question, enter the correct answer.\n");
    printf("Let's see how many you can get right!\n\n");
}

int askQuestion(Element el) {
    char answer[MAX_LENGTH];
    printf("What is the name of the element with symbol '%s'? ", el.symbol);
    fgets(answer, sizeof(answer), stdin);
    answer[strcspn(answer, "\n")] = 0;  // Remove trailing newline

    if (strcmp(answer, el.name) == 0) {
        printf("Correct!\n");
        return 1;
    } else {
        printf("Incorrect! The correct answer is %s.\n", el.name);
        return 0;
    }
}

int main() {
    int score = 0;

    printInstructions();

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        score += askQuestion(elements[i]);
    }

    printf("\nYour final score is: %d out of %d.\n", score, MAX_ELEMENTS);
    
    if (score == MAX_ELEMENTS) {
        printf("Outstanding! You're a periodic table master!\n");
    } else if (score >= MAX_ELEMENTS / 2) {
        printf("Good job! You have a decent understanding of elements.\n");
    } else {
        printf("Keep studying! There's always more to learn about the periodic table.\n");
    }

    return 0;
}