//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: unmistakable
#include <stdio.h>
#include <string.h>

#define NUM_ELEMENTS 10

typedef struct {
    int atomic_number;
    char name[20];
} Element;

void printQuizIntroduction() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked to provide the name of elements based on their atomic numbers.\n");
    printf("There are %d questions. Try to score as high as possible!\n\n", NUM_ELEMENTS);
}

void displayScore(int score) {
    printf("\nYour final score is: %d out of %d\n", score, NUM_ELEMENTS);
    if (score == NUM_ELEMENTS) {
        printf("Perfect score! You're a chemistry master!\n");
    } else if (score >= NUM_ELEMENTS / 2) {
        printf("Good job! You have a decent understanding of the periodic table.\n");
    } else {
        printf("Keep studying the periodic table! You can do better!\n");
    }
}

void startQuiz() {
    Element elements[NUM_ELEMENTS] = {
        {1, "Hydrogen"},
        {6, "Carbon"},
        {8, "Oxygen"},
        {26, "Iron"},
        {29, "Copper"},
        {47, "Silver"},
        {53, "Iodine"},
        {79, "Gold"},
        {82, "Lead"},
        {92, "Uranium"}
    };

    char userAnswer[20];
    int score = 0;

    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printf("What is the name of the element with atomic number %d? ", elements[i].atomic_number);
        fgets(userAnswer, sizeof(userAnswer), stdin);
        userAnswer[strcspn(userAnswer, "\n")] = 0; // Remove newline character

        if (strcasecmp(userAnswer, elements[i].name) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer is %s.\n", elements[i].name);
        }
        printf("\n");
    }

    displayScore(score);
}

int main() {
    printQuizIntroduction();
    startQuiz();
    return 0;
}