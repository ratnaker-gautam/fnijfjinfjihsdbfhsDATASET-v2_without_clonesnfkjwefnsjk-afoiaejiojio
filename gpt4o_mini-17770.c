//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_COLORS 8

const char *colors[NUM_COLORS] = {
    "\033[31m", // Red
    "\033[32m", // Green
    "\033[33m", // Yellow
    "\033[34m", // Blue
    "\033[35m", // Magenta
    "\033[36m", // Cyan
    "\033[37m", // White
    "\033[0m"   // Reset
};

char canvas[HEIGHT][WIDTH];

void *draw_pixel(void *arg) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    const char *color = colors[rand() % (NUM_COLORS - 1)];
    canvas[y][x] = '*'; // Set pixel character to '*'
    printf("%s%c\033[0m", color, '*'); // Print colored pixel
    fflush(stdout);
    usleep(100000); // Sleep to slow down drawing
    return NULL;
}

void initialize_canvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' '; // Initialize canvas with spaces
        }
    }
}

void print_canvas() {
    printf("\033[2J"); // Clear the screen
    printf("\033[H");  // Move cursor to the top left
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", canvas[y][x]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initialize_canvas();

    // Create multiple threads to draw pixels
    pthread_t threads[200];
    int thread_count = sizeof(threads) / sizeof(threads[0]);

    // Start pixel drawing threads
    for (int i = 0; i < thread_count; i++) {
        pthread_create(&threads[i], NULL, draw_pixel, NULL);
        usleep(50000); // Slight delay to simulate async
    }

    // Join all threads
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    print_canvas(); // Print final canvas with all drawn pixels
    printf("\033[0m"); // Reset colors
    return 0;
}