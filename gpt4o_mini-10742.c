//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: satisfied
#include <stdio.h>

void printDiamond(int n) {
    // Print the upper part of the diamond
    for (int i = 0; i < n; i++) {
        // Print spaces
        for (int j = n - i; j > 1; j--) {
            printf(" ");
        }
        // Print stars and pattern
        for (int j = 0; j <= i; j++) {
            printf("* ");
        }
        printf("\n");
    }

    // Print the lower part of the diamond
    for (int i = n - 1; i > 0; i--) {
        // Print spaces
        for (int j = n - i; j > 0; j--) {
            printf(" ");
        }
        // Print stars and pattern
        for (int j = 0; j < i; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

void printInvertedTriangle(int n) {
    // Print an inverted triangle
    for (int i = n; i > 0; i--) {
        // Print spaces
        for (int j = n - i; j > 0; j--) {
            printf(" ");
        }
        // Print stars and pattern
        for (int j = 0; j < i; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

void printHollowSquare(int size) {
    // Print a hollow square
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i == 0 || i == size - 1 || j == 0 || j == size - 1) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void printNumberPyramid(int levels) {
    // Print a number pyramid
    for (int i = 1; i <= levels; i++) {
        // Print spaces
        for (int j = levels; j > i; j--) {
            printf(" ");
        }
        // Print numbers
        for (int j = 1; j <= i; j++) {
            printf("%d ", j);
        }
        printf("\n");
    }
}

int main() {
    int size = 5; // Size of the shapes
    int levels = 5; // Levels for the pyramid

    printf("Diamond Shape:\n");
    printDiamond(size);
    
    printf("\nInverted Triangle:\n");
    printInvertedTriangle(size);
    
    printf("\nHollow Square:\n");
    printHollowSquare(size);
    
    printf("\nNumber Pyramid:\n");
    printNumberPyramid(levels);
    
    return 0;
}