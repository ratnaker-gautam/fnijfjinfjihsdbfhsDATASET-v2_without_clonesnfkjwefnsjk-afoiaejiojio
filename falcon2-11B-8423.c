//Falcon2-11B DATASET v1.0 Category: Pattern printing ; Style: futuristic
#include <stdio.h>

int main() {
    printf("Welcome to the year 2050!\n");
    printf("Today, we are going to explore the world of C Pattern printing!\n");
    
    printf("C Pattern printing is a technique used to print a pattern of characters in a specific shape or pattern. It is commonly used in graphics programming and pattern generation.\n");
    
    printf("In this program, we will create a C Pattern that resembles a futuristic circuit board.\n");
    printf("To do this, we will use the concept of nested loops and conditional statements.\n");
    
    printf("Let's get started!\n");
    
    int rows = 10; // Number of rows in the C Pattern
    int columns = 10; // Number of columns in the C Pattern
    int offset = 1; // Offset value for the circuit board pattern
    
    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < columns; column++) {
            if (row % 2 == 0 && column % 2 == 0) {
                printf("O"); // Print an "O" at the center of the circuit board
            } else if (row % 2 == 0 && column % 2 == 1) {
                printf(" "); // Print a space at the center of the circuit board
            } else if (row % 2 == 1 && column % 2 == 0) {
                printf(" "); // Print a space at the center of the circuit board
            } else {
                printf("X"); // Print an "X" at the center of the circuit board
            }
            
            if (row % 3 == 0 && column % 3 == 0) {
                printf(" "); // Print a space at the center of the circuit board
            } else if (row % 3 == 0 && column % 3 == 1) {
                printf("O"); // Print an "O" at the center of the circuit board
            } else if (row % 3 == 1 && column % 3 == 0) {
                printf("O"); // Print an "O" at the center of the circuit board
            } else {
                printf("X"); // Print an "X" at the center of the circuit board
            }
            
            if (row % 5 == 0 && column % 5 == 0) {
                printf(" "); // Print a space at the center of the circuit board
            } else if (row % 5 == 0 && column % 5 == 1) {
                printf("X"); // Print an "X" at the center of the circuit board
            } else if (row % 5 == 1 && column % 5 == 0) {
                printf("O"); // Print an "O" at the center of the circuit board
            } else {
                printf("O"); // Print an "O" at the center of the circuit board
            }
            
            if (row % 7 == 0 && column % 7 == 0) {
                printf(" "); // Print a space at the center of the circuit board
            } else if (row % 7 == 0 && column % 7 == 1) {
                printf("X"); // Print an "X" at the center of the circuit board
            } else if (row % 7 == 1 && column % 7 == 0) {
                printf("O"); // Print an "O" at the center of the circuit board
            } else {
                printf("O"); // Print an "O" at the center of the circuit board
            }
            
            if (row % 9 == 0 && column % 9 == 0) {
                printf(" "); // Print a space at the center of the circuit board
            } else if (row % 9 == 0 && column % 9 == 1) {
                printf("X"); // Print an "X" at the center of the circuit board
            } else if (row % 9 == 1 && column % 9 == 0) {
                printf("O"); // Print an "O" at the center of the circuit board
            } else {
                printf("O"); // Print an "O" at the center of the circuit board
            }
            
            if (row % 11 == 0 && column % 11 == 0) {
                printf(" "); // Print a space at the center of the circuit board
            } else if (row % 11 == 0 && column % 11 == 1) {
                printf("X"); // Print an "X" at the center of the circuit board
            } else if (row % 11 == 1 && column % 11 == 0) {
                printf("O"); // Print an "O" at the center of the circuit board
            } else {
                printf("O"); // Print an "O" at the center of the circuit board
            }
            
            printf(" "); // Print a space after each row
            
            if (row % 3 == 0 && column % 3 == 0) {
                printf(" "); // Print a space at the center of the circuit board
            } else if (row % 3 == 0 && column % 3 == 1) {
                printf("X"); // Print an "X" at the center of the circuit board
            } else if (row % 3 == 1 && column % 3 == 0) {
                printf("O"); // Print an "O" at the center of the circuit board
            } else {
                printf("O"); // Print an "O" at the center of the circuit board
            }
            
            if (row % 5 == 0 && column % 5 == 0) {
                printf(" "); // Print a space at the center of the circuit board
            } else if (row % 5 == 0 && column % 5 == 1) {
                printf("X"); // Print an "X" at the center of the circuit board
            } else if (row % 5 == 1 && column % 5 == 0) {
                printf("O"); // Print an "O" at the center of the circuit board
            } else {
                printf("O"); // Print an "O" at the center of the circuit board
            }
            
            if (row % 7 == 0 && column % 7 == 0) {
                printf(" "); // Print a space at the center of the circuit board
            } else if (row % 7 == 0 && column % 7 == 1) {
                printf("X"); // Print an "X" at the center of the circuit board
            } else if (row % 7 == 1 && column % 7 == 0) {
                printf("O"); // Print an "O" at the center of the circuit board
            } else {
                printf("O"); // Print an "O" at the center of the circuit board
            }
            
            if (row % 9 == 0 && column % 9 == 0) {
                printf(" "); // Print a space at the center of the circuit board
            } else if (row % 9 == 0 && column % 9 == 1) {
                printf("X"); // Print an "X" at the center of the circuit board
            } else if (row % 9 == 1 && column % 9 == 0) {
                printf("O"); // Print an "O" at the center of the circuit board
            } else {
                printf("O"); // Print an "O" at the center of the circuit board
            }
            
            if (row % 11 == 0 && column % 11 == 0) {
                printf(" "); // Print a space at the center of the circuit board
            } else if (row % 11 == 0 && column % 11 == 1) {
                printf("X"); // Print an "X" at the center of the circuit board
            } else if (row % 11 == 1 && column % 11 == 0) {
                printf("O"); // Print an "O" at the center of the circuit board
            } else {
                printf("O"); // Print an "O" at the center of the circuit board
            }
            
            printf("\n"); // Print a newline character after each row
            
            row++; // Increment the row value
            
            if (row >= rows) {
                column++; // Increment the column value
                row = 0; // Reset the row value
            }
        }
    }
    
    printf("Congratulations! You have successfully created a futuristic C Pattern!\n");
    
    return 0;
}