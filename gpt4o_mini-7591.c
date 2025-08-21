//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: curious
#include <stdio.h>

// Function to print a line of stars
void printStars(int count) {
    for (int i = 0; i < count; i++) {
        printf("* ");
    }
    printf("\n");
}

// Function to print a reversed line of stars
void printReverseStars(int count) {
    for (int i = count; i > 0; i--) {
        printf("* ");
    }
    printf("\n");
}

// Function to print an inverted triangle
void invertedTriangle(int levels) {
    printf("Inverted Triangle:\n");
    for (int i = levels; i > 0; i--) {
        printStars(i);
    }
}

// Function to print a right-angled triangle
void rightAngledTriangle(int levels) {
    printf("Right-Angled Triangle:\n");
    for (int i = 1; i <= levels; i++) {
        printStars(i);
    }
}

// Function to print a diamond shape
void diamond(int levels) {
    printf("Diamond Shape:\n");
    // Upper part
    for (int i = 1; i <= levels; i++) {
        for (int j = levels; j > i; j--) {
            printf(" ");
        }
        printStars(i);
    }
    // Lower part
    for (int i = levels - 1; i > 0; i--) {
        for (int j = levels; j > i; j--) {
            printf(" ");
        }
        printStars(i);
    }
}

// Function to print a hollow square
void hollowSquare(int size) {
    printf("Hollow Square:\n");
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

// Function to print a pyramid structure
void pyramid(int levels) {
    printf("Pyramid Structure:\n");
    for (int i = 1; i <= levels; i++) {
        for (int j = levels; j > i; j--) {
            printf(" ");
        }
        printStars(i * 2 - 1);
    }
}

// Main function
int main() {
    int levels = 5;
    int size = 5;

    // Call to different pattern functions
    invertedTriangle(levels);
    printf("\n===================================\n");
    rightAngledTriangle(levels);
    printf("\n===================================\n");
    diamond(levels);
    printf("\n===================================\n");
    hollowSquare(size);
    printf("\n===================================\n");
    pyramid(levels);
    printf("\n===================================\n");

    return 0;
}