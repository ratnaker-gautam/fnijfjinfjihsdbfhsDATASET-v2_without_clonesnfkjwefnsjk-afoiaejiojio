//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATTERN_LENGTH 100
#define MAX_STEPS 10

// Structure to hold the pattern and its current position
typedef struct {
    char pattern[MAX_PATTERN_LENGTH];
    int position;
} pattern_t;

// Function to print the pattern
void print_pattern(pattern_t* pattern) {
    for (int i = 0; i < MAX_PATTERN_LENGTH; i++) {
        if (i == pattern->position) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

// Function to move the pattern one step
void move_pattern(pattern_t* pattern) {
    pattern->position++;
    if (pattern->position >= MAX_PATTERN_LENGTH) {
        pattern->position = 0;
    }
}

int main() {
    // Create a pattern
    pattern_t pattern = {
        "Hello World",
        0
    };

    // Set the maximum number of steps
    int steps = 10;

    // Loop until the pattern is fully printed
    for (int i = 0; i < steps; i++) {
        // Print the current pattern
        print_pattern(&pattern);

        // Move the pattern one step
        move_pattern(&pattern);
    }

    return 0;
}