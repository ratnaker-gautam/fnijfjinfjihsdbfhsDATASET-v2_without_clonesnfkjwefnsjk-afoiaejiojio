//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: lively
#include <stdio.h>

// Function: Fibonacci Sequence Generator
// Purpose: Generates the Fibonacci sequence up to a specified number of terms
int* fibonacci(int numTerms) {
    // Create an array to store the Fibonacci sequence
    int* fibSequence = malloc(numTerms * sizeof(int));

    // Initialize the first two terms of the sequence
    fibSequence[0] = 0;
    fibSequence[1] = 1;

    // Generate the remaining terms of the sequence
    for (int i = 2; i < numTerms; i++) {
        fibSequence[i] = fibSequence[i - 1] + fibSequence[i - 2];
    }

    // Return the Fibonacci sequence
    return fibSequence;
}

// Function: Visualize Fibonacci Sequence
// Purpose: Visually represents the Fibonacci sequence using ASCII characters
void visualizeFibonacci(int* fibSequence, int numTerms) {
    // Create a grid to represent the Fibonacci sequence
    int grid[numTerms][numTerms];

    // Populate the grid with empty spaces
    for (int i = 0; i < numTerms; i++) {
        for (int j = 0; j < numTerms; j++) {
            grid[i][j] = ' ';
        }
    }

    // Fill in the grid with the Fibonacci numbers
    for (int i = 0; i < numTerms; i++) {
        for (int j = 0; j < fibSequence[i]; j++) {
            grid[i][j] = '*';
        }
    }

    // Rotate the grid 90 degrees clockwise
    for (int i = 0; i < numTerms / 2; i++) {
        for (int j = i; j < numTerms - i - 1; j++) {
            int temp = grid[i][j];
            grid[i][j] = grid[numTerms - j - 1][i];
            grid[numTerms - j - 1][i] = grid[numTerms - i - 1][numTerms - j - 1];
            grid[numTerms - i - 1][numTerms - j - 1] = grid[j][numTerms - i - 1];
            grid[j][numTerms - i - 1] = temp;
        }
    }

    // Print the Fibonacci visualization
    for (int i = 0; i < numTerms; i++) {
        for (int j = 0; j < numTerms; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Get the number of terms in the Fibonacci sequence
    int numTerms;
    printf("Enter the number of terms in the Fibonacci sequence: ");
    scanf("%d", &numTerms);

    // Generate the Fibonacci sequence
    int* fibSequence = fibonacci(numTerms);

    // Visualize the Fibonacci sequence
    visualizeFibonacci(fibSequence, numTerms);

    return 0;
}