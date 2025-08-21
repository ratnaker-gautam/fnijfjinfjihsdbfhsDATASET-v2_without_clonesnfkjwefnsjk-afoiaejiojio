//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_ITERATIONS 1000
#define MAX_WIDTH 800
#define MAX_HEIGHT 600
#define MAX_COLOR 255

int main(int argc, char **argv) {

    srand(time(NULL));

    // Initialize the screen
    int screen[MAX_WIDTH][MAX_HEIGHT];
    for (int i = 0; i < MAX_WIDTH; i++) {
        for (int j = 0; j < MAX_HEIGHT; j++) {
            screen[i][j] = rand() % MAX_COLOR;
        }
    }

    // Set the initial values for the fractal
    int x = (MAX_WIDTH / 2) - 200;
    int y = (MAX_HEIGHT / 2) - 200;
    int dx = 0;
    int dy = -500;
    int iterations = 0;

    // Generate the fractal
    while (iterations < MAX_ITERATIONS) {
        int color = rand() % MAX_COLOR;
        for (int i = 0; i < 3; i++) {
            int newX = x + i * dx;
            int newY = y + i * dy;
            if (newX >= 0 && newX < MAX_WIDTH && newY >= 0 && newY < MAX_HEIGHT) {
                screen[newX][newY] = color;
            }
        }
        iterations++;
        dx += 10;
        dy += 20;
    }

    // Print the fractal to the screen
    for (int i = 0; i < MAX_WIDTH; i++) {
        for (int j = 0; j < MAX_HEIGHT; j++) {
            printf("%d ", screen[i][j]);
        }
        printf("\n");
    }

    return 0;
}