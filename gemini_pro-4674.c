//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: ultraprecise
#include <stdio.h>

// Function to print a character c n times
void printCharNTimes(char c, int n) {
    for (int i = 0; i < n; i++) {
        printf("%c", c);
    }
}

// Function to print a line of characters c of length n
void printLine(char c, int n) {
    printCharNTimes(c, n);
    printf("\n");
}

// Function to print a triangle of characters c of height h
void printTriangle(char c, int h) {
    for (int i = 1; i <= h; i++) {
        printLine(c, i);
    }
}

// Function to print a square of characters c of side length s
void printSquare(char c, int s) {
    for (int i = 0; i < s; i++) {
        printLine(c, s);
    }
}

// Function to print a diamond of characters c of height h
void printDiamond(char c, int h) {
    for (int i = 1; i <= h; i++) {
        printLine(c, i);
    }
    for (int i = h - 1; i >= 1; i--) {
        printLine(c, i);
    }
}

// Function to print a pyramid of characters c of height h
void printPyramid(char c, int h) {
    for (int i = 1; i <= h; i++) {
        printLine(c, 2 * i - 1);
    }
}

// Function to print a hollow triangle of characters c of height h
void printHollowTriangle(char c, int h) {
    for (int i = 1; i <= h; i++) {
        if (i == 1 || i == h) {
            printLine(c, 2 * i - 1);
        } else {
            printf("%c", c);
            printCharNTimes(' ', 2 * (i - 1));
            printf("%c\n", c);
        }
    }
}

// Function to print a hollow square of characters c of side length s
void printHollowSquare(char c, int s) {
    for (int i = 1; i <= s; i++) {
        if (i == 1 || i == s) {
            printLine(c, s);
        } else {
            printf("%c", c);
            printCharNTimes(' ', s - 2);
            printf("%c\n", c);
        }
    }
}

// Function to print a hollow diamond of characters c of height h
void printHollowDiamond(char c, int h) {
    for (int i = 1; i <= h; i++) {
        if (i == 1 || i == h) {
            printLine(c, 2 * i - 1);
        } else {
            printf("%c", c);
            printCharNTimes(' ', 2 * (i - 1));
            printf("%c\n", c);
        }
    }
    for (int i = h - 1; i >= 1; i--) {
        if (i == 1 || i == h) {
            printLine(c, 2 * i - 1);
        } else {
            printf("%c", c);
            printCharNTimes(' ', 2 * (i - 1));
            printf("%c\n", c);
        }
    }
}

// Function to print a hollow pyramid of characters c of height h
void printHollowPyramid(char c, int h) {
    for (int i = 1; i <= h; i++) {
        if (i == 1 || i == h) {
            printLine(c, 2 * i - 1);
        } else {
            printf("%c", c);
            printCharNTimes(' ', 2 * (i - 1));
            printf("%c\n", c);
        }
    }
}

int main() {
    // Print a triangle of '*' characters of height 5
    printTriangle('*', 5);

    // Print a square of '*' characters of side length 5
    printSquare('*', 5);

    // Print a diamond of '*' characters of height 5
    printDiamond('*', 5);

    // Print a pyramid of '*' characters of height 5
    printPyramid('*', 5);

    // Print a hollow triangle of '*' characters of height 5
    printHollowTriangle('*', 5);

    // Print a hollow square of '*' characters of side length 5
    printHollowSquare('*', 5);

    // Print a hollow diamond of '*' characters of height 5
    printHollowDiamond('*', 5);

    // Print a hollow pyramid of '*' characters of height 5
    printHollowPyramid('*', 5);

    return 0;
}