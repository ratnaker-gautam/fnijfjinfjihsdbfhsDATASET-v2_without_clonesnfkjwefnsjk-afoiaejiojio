//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: mind-bending
#include <stdio.h>

void printDiamond(int n) {
    int space, stars;
    
    // Print top half of the diamond
    for (int i = 1; i <= n; i++) {
        for (space = i; space < n; space++) {
            printf(" ");
        }
        for (stars = 1; stars <= (2*i - 1); stars++) {
            printf("*");
        }
        printf("\n");
    }

    // Print bottom half of the diamond
    for (int i = n - 1; i >= 1; i--) {
        for (space = n; space > i; space--) {
            printf(" ");
        }
        for (stars = 1; stars <= (2*i - 1); stars++) {
            printf("*");
        }
        printf("\n");
    }
}

void printInvertedPyramid(int n) {
    for (int i = n; i >= 1; i--) {
        for (int j = 1; j <= n-i; j++) {
            printf(" ");
        }
        for (int k = 1; k <= (2*i - 1); k++) {
            printf("*");
        }
        printf("\n");
    }
}

void printRightTriangle(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

void printHollowRectangle(int rows, int cols) {
    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= cols; j++) {
            if (i == 1 || i == rows || j == 1 || j == cols) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void printSquare(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == 1 || i == n || j == 1 || j == n) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void printNumbersTriangle(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            printf("%d ", j);
        }
        printf("\n");
    }
}

void printCharTriangle(int n) {
    char c = 'A';
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            printf("%c ", c);
        }
        c++;
        printf("\n");
    }
}

void printRhombus(int n) {
    // Create the top half of the rhombus
    for (int i = 1; i <= n; i++) {
        for (int space = n; space > i; space--) {
            printf(" ");
        }
        for (int k = 1; k <= n; k++) {
            printf("* ");
        }
        printf("\n");
    }

    // Create the bottom half of the rhombus
    for (int i = 1; i <= n; i++) {
        for (int space = 1; space <= i; space++) {
            printf(" ");
        }
        for (int k = 1; k <= n; k++) {
            printf("* ");
        }
        printf("\n");
    }
}

void printPyramidWithSpaces(int n) {
    for (int i = 1; i <= n; i++) {
        for (int space = n; space > i; space--) {
            printf(" ");
        }
        for (int j = 1; j <= (2*i-1); j++) {
            if (j % 2 == 0) 
                printf(" ");
            else 
                printf("*");
        }
        printf("\n");
    }
}

int main() {
    int n = 5;

    printf("Diamond Pattern:\n");
    printDiamond(n);
    printf("\nInverted Pyramid Pattern:\n");
    printInvertedPyramid(n);
    printf("\nRight Triangle Pattern:\n");
    printRightTriangle(n);
    printf("\nHollow Rectangle Pattern (5x10):\n");
    printHollowRectangle(5, 10);
    printf("\nHollow Square Pattern:\n");
    printSquare(n);
    printf("\nNumbers Triangle Pattern:\n");
    printNumbersTriangle(n);
    printf("\nCharacter Triangle Pattern:\n");
    printCharTriangle(n);
    printf("\nRhombus Pattern:\n");
    printRhombus(n);
    printf("\nPyramid with Spaces Pattern:\n");
    printPyramidWithSpaces(n);

    return 0;
}