//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_PATTERN_LENGTH 100
#define MAX_ITERATIONS 1000

// Function to generate a random pattern
void generate_pattern(char *pattern, int length) {
    int i, j;
    for (i = 0; i < length; i++) {
        pattern[i] = 'X';
        for (j = 0; j < random() % 2; j++) {
            pattern[i] = (pattern[i] == 'X') ? 'O' : 'X';
        }
    }
}

// Function to print the pattern
void print_pattern(char *pattern) {
    int i;
    for (i = 0; i < strlen(pattern); i++) {
        putchar(pattern[i]);
    }
}

int main() {
    char pattern[MAX_PATTERN_LENGTH];
    int iterations = MAX_ITERATIONS;

    // Generate a random pattern
    generate_pattern(pattern, MAX_PATTERN_LENGTH);

    // Print the pattern
    print_pattern(pattern);

    // Loop until the user wants to stop
    while (iterations-- > 0) {
        // Generate a new pattern
        generate_pattern(pattern, MAX_PATTERN_LENGTH);

        // Print the new pattern
        print_pattern(pattern);

        // Ask the user if they want to stop
        printf("Do you want to stop? (y/n): ");
        char user_input;
        scanf(" %c", &user_input);

        // If the user wants to stop, break out of the loop
        if (user_input == 'y' || user_input == 'Y') {
            break;
        }
    }

    return 0;
}