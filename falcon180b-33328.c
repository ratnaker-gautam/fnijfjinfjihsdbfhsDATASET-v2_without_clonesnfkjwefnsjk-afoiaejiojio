//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int numElements, correctAnswers = 0;
    char input[10];
    struct element {
        char symbol[3];
        char name[20];
        int atomicNumber;
    };
    struct element elements[118];

    // Initialize elements array
    for (int i = 0; i < 118; i++) {
        sprintf(elements[i].symbol, "%c", 'A' + i);
        sprintf(elements[i].name, "Element %d", i+1);
        elements[i].atomicNumber = i+1;
    }

    // Shuffle elements array
    srand(time(NULL));
    for (int i = 0; i < 118; i++) {
        int j = rand() % 118;
        struct element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }

    // Display quiz instructions
    printf("Welcome to the C Periodic Table Quiz!\n");
    printf("In this quiz, you will be asked to identify elements based on their symbols.\n");
    printf("There are %d questions in total.\n", 118);
    printf("Good luck and have fun!\n\n");

    // Start quiz
    for (int i = 0; i < 118; i++) {
        printf("Question %d: What element has the symbol '%s'? ", i+1, elements[i].symbol);
        scanf("%s", input);

        // Check if answer is correct
        if (strcmp(input, elements[i].name) == 0) {
            correctAnswers++;
        }
    }

    // Display quiz results
    printf("\nCongratulations, you have completed the quiz!\n");
    printf("You got %d out of %d questions correct.\n", correctAnswers, 118);

    return 0;
}