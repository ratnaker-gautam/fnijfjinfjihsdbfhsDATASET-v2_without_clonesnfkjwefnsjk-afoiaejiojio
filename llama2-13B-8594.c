//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 100

void print_puzzle(char *message) {
    int i, j;
    char puzzle[MAX_LENGTH];

    // Generate a random puzzle
    for (i = 0; i < MAX_LENGTH; i++) {
        puzzle[i] = 'A' + (rand() % 26);
    }

    // Print the puzzle
    for (i = 0; i < MAX_LENGTH; i++) {
        for (j = 0; j < i; j++) {
            if (puzzle[j] == puzzle[i]) {
                break;
            }
        }
        if (j == i) {
            printf("%c", puzzle[i]);
        } else {
            printf("?");
        }
    }

    // Add a twist
    if (rand() % 2) {
        int k = rand() % MAX_LENGTH;
        puzzle[k] = puzzle[k] + 1;
    }

    // Print the puzzle again
    for (i = 0; i < MAX_LENGTH; i++) {
        for (j = 0; j < i; j++) {
            if (puzzle[j] == puzzle[i]) {
                break;
            }
        }
        if (j == i) {
            printf("%c", puzzle[i]);
        } else {
            printf("?");
        }
    }
}

int main() {
    char message[MAX_LENGTH];

    // Ask the user for a message
    printf("Enter a message (max 100 characters): ");
    fgets(message, MAX_LENGTH, stdin);

    // Print the puzzle
    print_puzzle(message);

    return 0;
}