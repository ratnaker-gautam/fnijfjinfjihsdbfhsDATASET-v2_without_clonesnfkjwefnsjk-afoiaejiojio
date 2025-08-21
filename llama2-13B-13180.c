//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PATTERN_LENGTH 20
#define MAX_WIDTH 50

// Function to generate a random pattern
void generate_pattern(char *pattern, int length) {
    int i, j;
    for (i = 0; i < length; i++) {
        // Generate a random character from the alphabet
        pattern[i] = 'a' + (rand() % 26);
        // Check if the character is a space, if so, skip it
        if (pattern[i] == ' ') {
            continue;
        }
        // Check if the character is already in the pattern, if so, skip it
        for (j = 0; j < i; j++) {
            if (pattern[j] == pattern[i]) {
                break;
            }
        }
        // If the character is not in the pattern, add it
        if (j == i) {
            pattern[j] = pattern[i];
        }
    }
}

// Function to print the pattern
void print_pattern(char *pattern, int width) {
    int i, j;
    for (i = 0; i < width; i++) {
        for (j = 0; j < strlen(pattern); j++) {
            if (i < j) {
                printf("%c", pattern[j]);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    char pattern[MAX_PATTERN_LENGTH];
    int width = MAX_WIDTH;

    // Generate a random pattern
    generate_pattern(pattern, sizeof(pattern));

    // Print the pattern with the specified width
    print_pattern(pattern, width);

    return 0;
}