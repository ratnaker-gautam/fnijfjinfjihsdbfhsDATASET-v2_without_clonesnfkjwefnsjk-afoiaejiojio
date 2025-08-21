//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118

typedef struct {
    char symbol[3];
    char name[20];
    int atomicNumber;
} Element;

Element periodicTable[MAX_ELEMENTS] = {
    {"H", "Hydrogen", 1},
    {"He", "Helium", 2},
    {"Li", "Lithium", 3},
    {"Be", "Beryllium", 4},
    // ... (add other elements)
    {"Og", "Oganesson", 118}
};

void shuffle(int *array, int size) {
    for (int i = 0; i < size; i++) {
        int j = rand() % size;
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void showInstructions() {
    printf("Welcome to the C Periodic Table Quiz!\n");
    printf("Instructions:\n");
    printf("1. You will be quizzed on the element names and symbols from the periodic table.\n");
    printf("2. Enter the correct symbol or name for the given atomic number.\n");
    printf("3. Type 'exit' to end the quiz at any time.\n");
    printf("4. Good luck!\n\n");
}

void quizUser() {
    int atomicNumbers[MAX_ELEMENTS];
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        atomicNumbers[i] = i + 1; // Fill with atomic numbers 1 to 118
    }

    shuffle(atomicNumbers, MAX_ELEMENTS);
    
    char answer[20];
    int score = 0;

    for (int i = 0; i < MAX_ELEMENTS; i++) {
        int num = atomicNumbers[i];

        printf("What is the symbol for element %d (%s)?\n", num, periodicTable[num - 1].name);
        printf("Your answer: ");
        scanf("%s", answer);

        if (strcmp(answer, "exit") == 0) {
            printf("Exiting the quiz. Your score: %d\n", score);
            return;
        }

        if (strcmp(answer, periodicTable[num - 1].symbol) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect! The correct answer is %s.\n", periodicTable[num - 1].symbol);
        }
        printf("Current Score: %d\n\n", score);
    }

    printf("Quiz finished! Your total score is: %d out of %d\n", score, MAX_ELEMENTS);
}

int main() {
    srand(time(NULL));
    showInstructions();
    quizUser();
    return 0;
}