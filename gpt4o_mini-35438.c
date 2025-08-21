//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print a diamond pattern
void printDiamond(int n) {
    int space;

    // Upper part of diamond
    for (int i = 0; i < n; i++) {
        for (space = 0; space < n - i - 1; space++) {
            printf(" ");
        }
        for (int j = 0; j < 2 * i + 1; j++) {
            printf("*");
        }
        printf("\n");
    }

    // Lower part of diamond
    for (int i = n - 2; i >= 0; i--) {
        for (space = 0; space < n - i - 1; space++) {
            printf(" ");
        }
        for (int j = 0; j < 2 * i + 1; j++) {
            printf("*");
        }
        printf("\n");
    }
}

// Function to define a unique pattern: pyramid of numbers
void printNumberPyramid(int height) {
    for (int i = 1; i <= height; i++) {
        // Print leading spaces
        for (int j = i; j < height; j++) {
            printf(" ");
        }
        // Print numbers
        for (int j = 1; j <= i; j++) {
            printf("%d ", j);
        }
        printf("\n");
    }
}

// Function to print inverted triangle of alphabets
void printAlphabetTriangle(int rows) {
    for (int i = rows; i >= 1; i--) {
        char ch = 'A';
        // Print spaces
        for (int j = 0; j < rows - i; j++) {
            printf(" ");
        }
        // Print the alphabets
        for (int j = 1; j <= i; j++) {
            printf("%c ", ch);
            ch++;
        }
        printf("\n");
    }
}

// Function for staircase pattern
void printStaircase(int steps) {
    for (int i = 1; i <= steps; i++) {
        for (int j = 1; j <= i; j++) {
            printf("# ");
        }
        printf("\n");
    }
}

// Function for grid pattern
void printGridPattern(int rows, int columns) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if ((i + j) % 2 == 0) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    int n = 5; // height of diamond
    int pyramidHeight = 5; // height of number pyramid
    int rows = 5; // height of alphabet triangle
    int steps = 5; // number of steps in staircase
    int gridRows = 5; // rows in grid pattern
    int gridColumns = 5; // columns in grid pattern

    printf("Diamond Pattern:\n");
    printDiamond(n); // Call to print diamond pattern
    printf("\nNumber Pyramid:\n");
    printNumberPyramid(pyramidHeight); // Call to print number pyramid
    printf("\nAlphabet Triangle:\n");
    printAlphabetTriangle(rows); // Call to print alphabet triangle
    printf("\nStaircase Pattern:\n");
    printStaircase(steps); // Call to print staircase
    printf("\nGrid Pattern:\n");
    printGridPattern(gridRows, gridColumns); // Call to print grid pattern

    return 0;
}