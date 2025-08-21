//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

char canvas[HEIGHT][WIDTH + 1]; // +1 for null-terminator

void *drawRoof(void *arg) {
    for (int y = 0; y < HEIGHT / 2; y++) {
        for (int x = WIDTH / 4 - y; x < WIDTH / 4 + y + 1; x++) {
            canvas[y][x] = '^';
        }
    }
    return NULL;
}

void *drawWalls(void *arg) {
    for (int y = HEIGHT / 2; y < HEIGHT - 1; y++) {
        for (int x = WIDTH / 4 - 1; x < (WIDTH * 3) / 4 + 1; x++) {
            canvas[y][x] = '#';
        }
    }
    return NULL;
}

void *drawDoor(void *arg) {
    for (int y = HEIGHT / 2 + 1; y < HEIGHT - 1; y++) {
        for (int x = WIDTH / 2 - 1; x < WIDTH / 2 + 1; x++) {
            canvas[y][x] = 'D';
        }
    }
    return NULL;
}

void *drawWindows(void *arg) {
    canvas[HEIGHT / 4 + 1][WIDTH / 4 - 1] = 'O';
    canvas[HEIGHT / 4 + 1][WIDTH / 4] = 'O';
    
    canvas[HEIGHT / 4 + 1][WIDTH * 3 / 4 - 1] = 'O';
    canvas[HEIGHT / 4 + 1][WIDTH * 3 / 4] = 'O';
    return NULL;
}

void printCanvas() {
    for (int y = 0; y < HEIGHT; y++) {
        canvas[y][WIDTH] = '\0'; // null-terminate each line
        printf("%s\n", canvas[y]);
    }
}

void clearCanvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

int main() {
    pthread_t threads[4];
    
    clearCanvas();

    // Create threads for different parts of the house
    pthread_create(&threads[0], NULL, drawRoof, NULL);
    pthread_create(&threads[1], NULL, drawWalls, NULL);
    pthread_create(&threads[2], NULL, drawDoor, NULL);
    pthread_create(&threads[3], NULL, drawWindows, NULL);
    
    // Wait for all threads to finish
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the final canvas
    printCanvas();

    return 0;
}