//Code Llama-13B DATASET v1.0 Category: Periodic Table Quiz ; Style: inquisitive
// Periodic Table Quiz Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random integer between 1 and 118
int getRandomElement() {
    return rand() % 118 + 1;
}

// Function to display the periodic table
void displayPeriodicTable(int elements[118]) {
    for (int i = 1; i <= 118; i++) {
        printf("%d\t", elements[i]);
        if (i % 10 == 0) {
            printf("\n");
        }
    }
}

// Function to ask a question and get the user's answer
int askQuestion(int elements[118], int elementIndex) {
    char answer[10];
    printf("What is the name of the element with the atomic number %d? ", elements[elementIndex]);
    scanf("%s", answer);
    return strcmp(answer, elements[elementIndex]) == 0;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create an array to store the elements
    int elements[118];

    // Populate the array with random elements
    for (int i = 0; i < 118; i++) {
        elements[i] = getRandomElement();
    }

    // Display the periodic table
    displayPeriodicTable(elements);

    // Ask questions and get the user's answers
    for (int i = 0; i < 118; i++) {
        if (!askQuestion(elements, i)) {
            printf("You got %d out of 118 correct.\n", i + 1);
            return 0;
        }
    }

    // The user got all 118 elements correct
    printf("You got all 118 elements correct!\n");
    return 0;
}