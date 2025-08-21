//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: invasive
#include <stdio.h>

void printBanner() {
    printf("====================================\n");
    printf("       Creative Pattern Printing     \n");
    printf("====================================\n");
}

void printPyramid(int height) {
    printf("\nPyramid Pattern:\n");
    for (int i = 1; i <= height; i++) {
        for (int j = height; j > i; j--) {
            printf(" ");
        }
        for (int k = 1; k <= (2 * i - 1); k++) {
            printf("*");
        }
        printf("\n");
    }
}

void printDiamond(int height) {
    printf("\nDiamond Pattern:\n");
    for (int i = 1; i <= height; i++) {
        for (int j = height; j > i; j--) {
            printf(" "); 
        }
        for (int k = 1; k <= (2 * i - 1); k++) {
            printf("*");
        }
        printf("\n");
    }
    for (int i = height - 1; i >= 1; i--) {
        for (int j = height; j > i; j--) {
            printf(" ");
        }
        for (int k = 1; k <= (2 * i - 1); k++) {
            printf("*");
        }
        printf("\n");
    }
}

void printHollowSquare(int size) {
    printf("\nHollow Square Pattern:\n");
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i == 0 || i == size - 1 || j == 0 || j == size - 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void printInvertedPyramid(int height) {
    printf("\nInverted Pyramid Pattern:\n");
    for (int i = height; i >= 1; i--) {
        for (int j = height; j - j > i; j--) {
            printf(" ");
        }
        for (int k = 1; k <= (2 * i - 1); k++) {
            printf("*");
        }
        printf("\n");
    }
}

void printRightAngledTriangle(int height) {
    printf("\nRight Angled Triangle Pattern:\n");
    for (int i = 1; i <= height; i++) {
        for (int j = 1; j <= i; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int main() {
    printBanner();

    int height = 5;
    printPyramid(height);
    printDiamond(height);
    printHollowSquare(7);
    printInvertedPyramid(height);
    printRightAngledTriangle(height);

    return 0;
}