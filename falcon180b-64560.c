//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define NUM_QUESTIONS 10

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    int group;
    int period;
};

struct element elements[NUM_ELEMENTS] = {
    {"H", 'Hydrogen', 1, 1, 1},
    {"He", 'Helium', 2, 18, 1},
    {"Li", 'Lithium', 3, 1, 2},
    {"Be", 'Beryllium', 4, 2, 2},
    {"B", 'Boron', 5, 13, 2},
    {"C", 'Carbon', 6, 14, 2},
    {"N", 'Nitrogen', 7, 15, 2},
    {"O", 'Oxygen', 8, 16, 2},
    {"F", 'Fluorine', 9, 17, 2},
    {"Ne", 'Neon', 10, 18, 2}
};

void shuffleArray(int arr[], int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        int j = rand() % n;
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int score = 0;
    int numCorrect = 0;
    int userAnswer;
    int correctAnswer;

    printf("Welcome to the Periodic Table Quiz!\n\n");

    for (int i = 0; i < NUM_QUESTIONS; i++) {
        shuffleArray(elements, NUM_ELEMENTS);

        printf("Question %d:\n", i+1);
        printf("Element: %s\n", elements[i].symbol);
        printf("Atomic Number: %d\n", elements[i].atomic_number);
        printf("Group: %d\n", elements[i].group);
        printf("Period: %d\n", elements[i].period);

        scanf("%d", &userAnswer);
        correctAnswer = elements[i].atomic_number;

        if (userAnswer == correctAnswer) {
            numCorrect++;
            printf("Correct!\n");
        } else {
            printf("Incorrect. The correct answer is %d.\n", correctAnswer);
        }
    }

    printf("\nYour final score is %d out of %d.\n", numCorrect, NUM_QUESTIONS);

    return 0;
}