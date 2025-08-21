//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 100
#define M 10

// Function to generate a random number between 0 and 1
float ran() {
    return (float)rand() / RAND_MAX;
}

// Function to generate a random pattern
void print_pattern(int n) {
    int i, j;
    char str[N];

    // Initialize the pattern with random values
    for (i = 0; i < N; i++) {
        str[i] = 'X';
    }

    // Generate a random number between 0 and N-1 to determine the starting position
    int start = ran() * (N - 1);

    // Generate a random number between 0 and M to determine the length of the pattern
    int len = ran() * (M - 1);

    // Print the pattern
    for (j = 0; j < len; j++) {
        if (ran() < 0.5) {
            str[start + j] = 'O';
        } else {
            str[start + j] = 'X';
        }
    }

    // Print the pattern
    for (i = 0; i < N; i++) {
        printf("%c", str[i]);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        print_pattern(N);
    }

    return 0;
}