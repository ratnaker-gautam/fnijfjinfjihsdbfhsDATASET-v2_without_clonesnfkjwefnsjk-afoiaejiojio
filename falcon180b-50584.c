//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the number of rows and columns for the pattern
#define ROWS 20
#define COLS 30

// Define the characters to be used in the pattern
char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+{}[];:,.<>?";

// Function to generate a random number within a range
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random character from the defined set
char rand_char() {
    return chars[rand_range(0, strlen(chars) - 1)];
}

// Function to print the pattern
void print_pattern(int rows, int cols) {
    int i, j;

    // Print the first row with a random character
    for (j = 0; j < cols; j++) {
        printf("%c", rand_char());
    }
    printf("\n");

    // Print the remaining rows with the same character as the first row
    for (i = 1; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%c", rand_char());
        }
        printf("\n");
    }
}

// Function to print a message with a delay
void print_message(char *message, int delay) {
    int i;

    printf("%s", message);
    fflush(stdout);

    for (i = 0; i < delay; i++) {
        printf("\b");
        fflush(stdout);
        usleep(100000);
    }
}

int main() {
    int rows = ROWS;
    int cols = COLS;
    int delay = 100;

    // Print the pattern
    print_pattern(rows, cols);

    // Print a message with a delay
    print_message("Press any key to exit...", delay);

    // Wait for input before exiting
    getchar();

    return 0;
}