//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 30
#define NUM_THREADS 6

// Define colors as ANSI escape codes
const char *colors[] = {
    "\033[41m", // Red
    "\033[43m", // Yellow
    "\033[42m", // Green
    "\033[44m", // Blue
    "\033[45m", // Magenta
    "\033[46m", // Cyan
    "\033[0m"   // Reset
};

const char *pixel = "  "; // Two spaces to represent a pixel block

typedef struct {
    int line;
} thread_data;

void* draw_pixel_art(void* arg) {
    thread_data* data = (thread_data*)arg;
    int line = data->line;

    for (int x = 0; x < WIDTH; x++) {
        if (line % 5 == 0) {
            printf("%s%s", colors[0], pixel); // Red
        } else if (line % 5 == 1) {
            printf("%s%s", colors[1], pixel); // Yellow
        } else if (line % 5 == 2) {
            printf("%s%s", colors[2], pixel); // Green
        } else if (line % 5 == 3) {
            printf("%s%s", colors[3], pixel); // Blue
        } else {
            printf("%s%s", colors[4], pixel); // Magenta
        }
    }
    printf("%s\n", colors[5]); // Reset color at end of line
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data data[NUM_THREADS];

    // Create threads for drawing pixel art
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].line = i;
        if (pthread_create(&threads[i], NULL, draw_pixel_art, (void*)&data[i]) != 0) {
            perror("Failed to create thread");
            exit(1);
        }
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}