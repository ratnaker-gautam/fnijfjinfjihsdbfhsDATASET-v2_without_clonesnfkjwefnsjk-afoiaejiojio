//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_PATTERNS 10

// Function to print a pattern
void print_pattern(int rows, int cols, int pattern) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (pattern == 1) {
                printf("*");
            } else if (pattern == 2) {
                printf("-");
            } else if (pattern == 3) {
                printf("+");
            } else if (pattern == 4) {
                printf("|");
            } else if (pattern == 5) {
                printf("~");
            } else if (pattern == 6) {
                printf("@");
            } else if (pattern == 7) {
                printf("#");
            } else if (pattern == 8) {
                printf("%");
            } else if (pattern == 9) {
                printf("&");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to generate a random pattern
int generate_pattern() {
    int pattern = rand() % 10;
    return pattern;
}

// Function to generate a random number of rows and columns
void generate_size() {
    int rows = rand() % MAX_ROWS + 1;
    int cols = rand() % MAX_COLS + 1;
    printf("Rows: %d\nColumns: %d\n", rows, cols);
}

int main() {
    int rows, cols, i;

    // Seed the random number generator
    srand(time(NULL));

    // Generate the size of the pattern
    generate_size();

    // Print the pattern
    for (i = 0; i < MAX_PATTERNS; i++) {
        print_pattern(rows, cols, generate_pattern());
        printf("\n");
    }

    return 0;
}