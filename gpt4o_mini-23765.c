//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: artistic
#include <stdio.h>

void printDiamondPattern(int n) {
    int spaces, stars;

    // Upper part of the diamond
    for (int i = 0; i < n; i++) {
        // Print spaces
        spaces = n - i - 1;
        for (int j = 0; j < spaces; j++) {
            printf(" ");
        }
        // Print stars
        stars = 2 * i + 1;
        for (int j = 0; j < stars; j++) {
            printf("*");
        }
        printf("\n");
    }

    // Lower part of the diamond
    for (int i = n - 2; i >= 0; i--) {
        // Print spaces
        spaces = n - i - 1;
        for (int j = 0; j < spaces; j++) {
            printf(" ");
        }
        // Print stars
        stars = 2 * i + 1;
        for (int j = 0; j < stars; j++) {
            printf("*");
        }
        printf("\n");
    }
}

void printBorder(int n) {
    for (int i = 0; i < n * 2 - 1; i++) {
        printf("#");
    }
    printf("\n");
}

int main() {
    int size;

    // Artistically displaying the welcome message
    printf("          Welcome to the Diamond Pattern Artistry          \n");
    printBorder(10);
    
    // Getting user input
    printf("Enter the number of rows for the diamond shape (1-20): ");
    scanf("%d", &size);

    // Input validation
    while (size < 1 || size > 20) {
        printf("Please enter a valid number between 1 and 20: ");
        scanf("%d", &size);
    }

    // Printing the diamond pattern
    printf("\nHere is your diamond pattern:\n");
    printDiamondPattern(size);

    // Thank you message
    printBorder(10);
    printf("            Thank you for using the diamond artist!           \n");
    printBorder(10);
    
    return 0;
}