//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print a pattern
void print_pattern(int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if ((i + j) % 2 == 0) {
                printf("*\t");
            } else {
                printf("\t");
            }
        }
        printf("\n");
    }
}

// Function to generate a random number between min and max
int generate_random(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random pattern of size n
void generate_pattern(int n) {
    int i, j;
    int pattern[n][n];
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            pattern[i][j] = generate_random(0, 1);
        }
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (pattern[i][j] == 0) {
                printf("*\t");
            } else {
                printf("\t");
            }
        }
        printf("\n");
    }
}

int main() {
    int n, size;
    printf("Enter the size of the pattern: ");
    scanf("%d", &size);
    srand(time(NULL));
    n = generate_random(size / 2, size - 1);
    printf("The size of the pattern is: %d\n", n);
    print_pattern(n);
    generate_pattern(n);
    return 0;
}