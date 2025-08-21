//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define NAME_LENGTH 20

struct Element {
    char name[NAME_LENGTH];
    char symbol[3];
    int atomicNumber;
};

struct Element elements[MAX_ELEMENTS] = {
    {"Hydrogen", "H", 1},
    {"Helium", "He", 2},
    {"Lithium", "Li", 3},
    {"Beryllium", "Be", 4},
    {"Boron", "B", 5},
    {"Carbon", "C", 6},
    {"Nitrogen", "N", 7},
    {"Oxygen", "O", 8},
    {"Fluorine", "F", 9},
    {"Neon", "Ne", 10},
    // ... (Add all elements up to element 118)
    {"Oganesson", "Og", 118}
};

void shuffle(int *array, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int quiz(int atomicNumber) {
    char answer[3];
    printf("What is the symbol for the element with atomic number %d? ", atomicNumber);
    scanf("%s", answer);
    // Convert answer to uppercase for case-insensitive comparison
    for (int i = 0; answer[i]; i++) {
        answer[i] = toupper(answer[i]);
    }
    
    if (strcmp(answer, elements[atomicNumber - 1].symbol) == 0) {
        printf("Correct!\n");
        return 1;
    } else {
        printf("Incorrect. The correct answer is %s\n", elements[atomicNumber - 1].symbol);
        return 0;
    }
}

int main() {
    srand(time(NULL));
    
    int atomicNumbers[MAX_ELEMENTS];
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        atomicNumbers[i] = i + 1;
    }
    
    shuffle(atomicNumbers, MAX_ELEMENTS);

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked for the chemical symbol of a randomly selected element.\n\n");

    int score = 0;
    for (int i = 0; i < 10; i++) { // Ask 10 questions
        int atomicNumber = atomicNumbers[i];
        score += quiz(atomicNumber);
    }

    printf("\nYour total score is: %d out of 10\n", score);
    if (score >= 8) {
        printf("Excellent knowledge of the elements!\n");
    } else if (score >= 5) {
        printf("Good job, but there's room for improvement.\n");
    } else {
        printf("Keep learning about the elements!\n");
    }

    return 0;
}