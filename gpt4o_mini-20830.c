//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: light-weight
#include <stdio.h>

void printPyramid(int n) {
    int space;
    for (int i = 1; i <= n; i++) {
        for (space = n; space > i; space--)
            printf(" ");
        for (int j = 1; j <= (2 * i - 1); j++)
            printf("%d", i);
        printf("\n");
    }
}

void printDiamond(int n) {
    int space;
    for (int i = 1; i <= n; i++) {
        for (space = n; space > i; space--)
            printf(" ");
        for (int j = 1; j <= (2 * i - 1); j++)
            printf("*");
        printf("\n");
    }
    for (int i = n - 1; i >= 1; i--) {
        for (space = n; space > i; space--)
            printf(" ");
        for (int j = 1; j <= (2 * i - 1); j++)
            printf("*");
        printf("\n");
    }
}

void printNumberPattern(int rows) {
    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= i; j++)
            printf("%d ", j);
        printf("\n");
    }
}

void printReverseNumberPattern(int rows) {
    for (int i = rows; i >= 1; i--) {
        for (int j = 1; j <= i; j++)
            printf("%d ", j);
        printf("\n");
    }
}

void printHollowSquare(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == 1 || i == n || j == 1 || j == n)
                printf("*");
            else
                printf(" ");
        }
        printf("\n");
    }
}

void printFancyPattern(int n) {
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) {
            if ((i + j) % 2 == 0)
                printf("1 ");
            else
                printf("0 ");
        }
        printf("\n");
    }
}

int main() {
    int rows = 5;
    printf("Pyramidal Pattern:\n");
    printPyramid(rows);
    
    printf("\nDiamond Pattern:\n");
    printDiamond(rows);

    printf("\nNumber Pattern:\n");
    printNumberPattern(rows);
    
    printf("\nReverse Number Pattern:\n");
    printReverseNumberPattern(rows);

    int squareSize = 5;
    printf("\nHollow Square Pattern:\n");
    printHollowSquare(squareSize);

    printf("\nFancy Pattern:\n");
    printFancyPattern(rows);

    return 0;
}