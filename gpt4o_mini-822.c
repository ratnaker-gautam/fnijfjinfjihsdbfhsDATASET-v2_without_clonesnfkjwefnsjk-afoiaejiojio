//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_ELEMENTS 10

typedef struct {
    char name[20];
    char symbol[3];
    int atomicNumber;
} Element;

Element elements[NUM_ELEMENTS] = {
    {"Hydrogen", "H", 1},
    {"Helium", "He", 2},
    {"Lithium", "Li", 3},
    {"Beryllium", "Be", 4},
    {"Boron", "B", 5},
    {"Carbon", "C", 6},
    {"Nitrogen", "N", 7},
    {"Oxygen", "O", 8},
    {"Fluorine", "F", 9},
    {"Neon", "Ne", 10}
};

void shuffle(int *array, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void askQuestion(int index) {
    char userAnswer[3];
    printf("What is the symbol of %s? ", elements[index].name);
    scanf("%s", userAnswer);

    if (strcmp(userAnswer, elements[index].symbol) == 0) {
        printf("Correct!\n");
    } else {
        printf("Wrong! The correct answer is %s.\n", elements[index].symbol);
    }
}

int main() {
    srand(time(NULL));
    
    int indices[NUM_ELEMENTS];
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        indices[i] = i;
    }
    
    shuffle(indices, NUM_ELEMENTS);

    int score = 0;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked about the symbols of various elements.\n");

    for (int i = 0; i < NUM_ELEMENTS; i++) {
        printf("\nQuestion %d:\n", i + 1);
        askQuestion(indices[i]);
        printf("Your score is: %d out of %d\n", score, i + 1);
    }

    printf("\nThank you for playing the Periodic Table Quiz!\n");
    
    return 0;
}