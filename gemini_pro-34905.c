//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

// Function to print a square of size n
void printSquare(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

// Function to print a triangle of height n
void printTriangle(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= i; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

// Function to print a diamond of size n
void printDiamond(int n) {
    // Print the upper half of the diamond
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            printf("  ");
        }
        for (int j = 0; j <= i; j++) {
            printf("* ");
        }
        printf("\n");
    }
    // Print the lower half of the diamond
    for (int i = n - 1; i >= 0; i--) {
        for (int j = 0; j < n - i - 1; j++) {
            printf("  ");
        }
        for (int j = 0; j <= i; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

// Function to print a Christmas tree of height n
void printChristmasTree(int n) {
    // Print the trunk of the tree
    for (int i = 0; i < n - 1; i++) {
        printf("  ");
    }
    printf("*\n");
    // Print the branches of the tree
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            printf("  ");
        }
        for (int j = 0; j <= i; j++) {
            printf("* ");
        }
        printf("\n");
    }
    // Print the base of the tree
    for (int i = 0; i < n; i++) {
        printf("  ");
    }
    printf("***\n");
}

// Main function
int main() {
    // Print a square of size 5
    printSquare(5);
    printf("\n");
    // Print a triangle of height 5
    printTriangle(5);
    printf("\n");
    // Print a diamond of size 5
    printDiamond(5);
    printf("\n");
    // Print a Christmas tree of height 5
    printChristmasTree(5);
    return 0;
}