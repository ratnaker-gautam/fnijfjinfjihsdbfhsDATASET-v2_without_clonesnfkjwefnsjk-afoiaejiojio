//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: modular
#include <stdio.h>

// Function to print a hollow rectangle
void printHollowRectangle(int height, int width) {
    // Iterate over the rows
    for (int i = 0; i < height; i++) {
        // Iterate over the columns
        for (int j = 0; j < width; j++) {
            // Print the top and bottom borders
            if (i == 0 || i == height - 1) {
                printf("*");
            }
            // Print the left and right borders
            else if (j == 0 || j == width - 1) {
                printf("*");
            }
            // Print spaces for the interior
            else {
                printf(" ");
            }
        }
        // Move to the next line
        printf("\n");
    }
}

// Function to print a solid rectangle
void printSolidRectangle(int height, int width) {
    // Iterate over the rows
    for (int i = 0; i < height; i++) {
        // Iterate over the columns
        for (int j = 0; j < width; j++) {
            // Print asterisks for all cells
            printf("*");
        }
        // Move to the next line
        printf("\n");
    }
}

// Function to print a right triangle
void printRightTriangle(int height) {
    // Iterate over the rows
    for (int i = 0; i < height; i++) {
        // Iterate over the columns
        for (int j = 0; j <= i; j++) {
            // Print asterisks for all cells
            printf("*");
        }
        // Move to the next line
        printf("\n");
    }
}

// Function to print a left triangle
void printLeftTriangle(int height) {
    // Iterate over the rows
    for (int i = 0; i < height; i++) {
        // Iterate over the columns
        for (int j = 0; j < height - i; j++) {
            // Print asterisks for all cells
            printf("*");
        }
        // Move to the next line
        printf("\n");
    }
}

// Function to print a diamond
void printDiamond(int height) {
    // Print the upper half of the diamond
    for (int i = 0; i < height; i++) {
        // Print spaces for the leading spaces
        for (int j = 0; j < height - i - 1; j++) {
            printf(" ");
        }
        // Print asterisks for the current row
        for (int j = 0; j < 2 * i + 1; j++) {
            printf("*");
        }
        // Move to the next line
        printf("\n");
    }
    // Print the lower half of the diamond
    for (int i = height - 2; i >= 0; i--) {
        // Print spaces for the leading spaces
        for (int j = 0; j < height - i - 1; j++) {
            printf(" ");
        }
        // Print asterisks for the current row
        for (int j = 0; j < 2 * i + 1; j++) {
            printf("*");
        }
        // Move to the next line
        printf("\n");
    }
}

// Function to print a staircase
void printStaircase(int height) {
    // Iterate over the rows
    for (int i = 0; i < height; i++) {
        // Iterate over the columns
        for (int j = 0; j <= i; j++) {
            // Print asterisks for all cells
            printf("*");
        }
        // Move to the next line
        printf("\n");
    }
}

// Function to print a reverse staircase
void printReverseStaircase(int height) {
    // Iterate over the rows
    for (int i = height - 1; i >= 0; i--) {
        // Iterate over the columns
        for (int j = 0; j <= i; j++) {
            // Print asterisks for all cells
            printf("*");
        }
        // Move to the next line
        printf("\n");
    }
}

// Function to print a pyramid
void printPyramid(int height) {
    // Iterate over the rows
    for (int i = 0; i < height; i++) {
        // Print spaces for the leading spaces
        for (int j = 0; j < height - i - 1; j++) {
            printf(" ");
        }
        // Print asterisks for the current row
        for (int j = 0; j < 2 * i + 1; j++) {
            printf("*");
        }
        // Move to the next line
        printf("\n");
    }
}

// Function to print a reverse pyramid
void printReversePyramid(int height) {
    // Iterate over the rows
    for (int i = height - 1; i >= 0; i--) {
        // Print spaces for the leading spaces
        for (int j = 0; j < height - i - 1; j++) {
            printf(" ");
        }
        // Print asterisks for the current row
        for (int j = 0; j < 2 * i + 1; j++) {
            printf("*");
        }
        // Move to the next line
        printf("\n");
    }
}

// Function to print a Christmas tree
void printChristmasTree(int height) {
    // Iterate over the rows
    for (int i = 0; i < height; i++) {
        // Print spaces for the leading spaces
        for (int j = 0; j < height - i - 1; j++) {
            printf(" ");
        }
        // Print asterisks for the current row
        for (int j = 0; j < 2 * i + 1; j++) {
            printf("*");
        }
        // Move to the next line
        printf("\n");
    }
    // Print the trunk of the tree
    for (int i = 0; i < height - 1; i++) {
        // Print spaces for the leading spaces
        for (int j = 0; j < height - 2; j++) {
            printf(" ");
        }
        // Print the trunk
        printf("***");
        // Move to the next line
        printf("\n");
    }
}

int main() {
    // Print a hollow rectangle
    printHollowRectangle(5, 10);
    printf("\n");

    // Print a solid rectangle
    printSolidRectangle(5, 10);
    printf("\n");

    // Print a right triangle
    printRightTriangle(5);
    printf("\n");

    // Print a left triangle
    printLeftTriangle(5);
    printf("\n");

    // Print a diamond
    printDiamond(5);
    printf("\n");

    // Print a staircase
    printStaircase(5);
    printf("\n");

    // Print a reverse staircase
    printReverseStaircase(5);
    printf("\n");

    // Print a pyramid
    printPyramid(5);
    printf("\n");

    // Print a reverse pyramid
    printReversePyramid(5);
    printf("\n");

    // Print a Christmas tree
    printChristmasTree(5);

    return 0;
}