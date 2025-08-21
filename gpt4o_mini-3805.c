//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: future-proof
#include <stdio.h>

void printDiamond(int n) {
    // Upper part of the diamond
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n - 1; j++) {
            printf(" "); // Print spaces
        }
        for (int j = 0; j <= i; j++) {
            printf("* "); // Print stars
        }
        printf("\n");
    }
    // Lower part of the diamond
    for (int i = n - 2; i >= 0; i--) {
        for (int j = n - 1; j > i; j--) {
            printf(" "); // Print spaces
        }
        for (int j = 0; j <= i; j++) {
            printf("* "); // Print stars
        }
        printf("\n");
    }
}

void printPyramid(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n - 1; j++) {
            printf(" "); // Print spaces
        }
        for (int j = 0; j <= i; j++) {
            printf("* "); // Print stars
        }
        printf("\n");
    }
}

void printInvertedPyramid(int n) {
    for (int i = n; i > 0; i--) {
        for (int j = n - 1; j > n - i; j--) {
            printf(" "); // Print spaces
        }
        for (int j = 0; j < i; j++) {
            printf("* "); // Print stars
        }
        printf("\n");
    }
}

void printHollowDiamond(int n) {
    // Upper part of the hollow diamond
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n - 1; j++) {
            printf(" ");
        }
        printf("*"); // Print first star
        if (i > 0) {
            for (int j = 0; j < 2 * i - 1; j++) {
                printf(" "); // Print spaces in between
            }
            printf("*"); // Print second star
        }
        printf("\n");
    }
    // Lower part of the hollow diamond
    for (int i = n - 2; i >= 0; i--) {
        for (int j = n - 1; j > i; j--) {
            printf(" ");
        }
        printf("*"); // Print first star
        if (i > 0) {
            for (int j = 0; j < 2 * i - 1; j++) {
                printf(" "); // Print spaces in between
            }
            printf("*"); // Print second star
        }
        printf("\n");
    }
}

int main() {
    int height = 5;
    
    printf("Diamond Pattern:\n");
    printDiamond(height);
    
    printf("\nPyramid Pattern:\n");
    printPyramid(height);
    
    printf("\nInverted Pyramid Pattern:\n");
    printInvertedPyramid(height);
    
    printf("\nHollow Diamond Pattern:\n");
    printHollowDiamond(height);

    return 0;
}