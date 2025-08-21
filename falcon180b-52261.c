//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to generate fractal
void generateFractal(int x, int y, int depth) {
    // Set initial values
    int color = 0;
    int maxDepth = 10;
    int threshold = 4;

    // Generate fractal
    for (int i = 0; i < threshold; i++) {
        color++;
        if (color > maxDepth) {
            color = 0;
        }
        printf("\033[38;5;%dm ", color);
    }
}

// Function to generate fractal pattern
void generatePattern(int x, int y, int depth) {
    // Set initial values
    int color = 0;
    int maxDepth = 10;
    int threshold = 4;

    // Generate fractal pattern
    for (int i = 0; i < threshold; i++) {
        for (int j = 0; j < threshold; j++) {
            color++;
            if (color > maxDepth) {
                color = 0;
            }
            printf("\033[38;5;%dm ", color);
        }
        printf("\n");
    }
}

int main() {
    // Set initial values
    srand(time(NULL));
    int x = rand() % 80;
    int y = rand() % 25;
    int depth = rand() % 10;

    // Generate fractal
    printf("\n\033[1;31mPost-Apocalyptic Fractal Generation\033[0m\n\n");
    for (int i = 0; i < depth; i++) {
        generateFractal(x, y, i);
    }

    // Generate fractal pattern
    printf("\n\n\033[1;31mPost-Apocalyptic Fractal Pattern\033[0m\n");
    for (int i = 0; i < depth; i++) {
        for (int j = 0; j < depth; j++) {
            generatePattern(x, y, i);
        }
    }

    return 0;
}