//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 20

void draw_frame(char screen[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                screen[y][x] = '#'; // Frame borders
            } else {
                screen[y][x] = ' '; // Space inside frame
            }
        }
    }
}

void draw_rendering(char screen[HEIGHT][WIDTH], int frame_number) {
    // Create an artistic pattern that changes with each frame
    for (int y = 1; y < HEIGHT - 1; y++) {
        for (int x = 1; x < WIDTH - 1; x++) {
            if ((x + frame_number) % 2 == 0 && (y + frame_number) % 3 == 0) {
                screen[y][x] = '*'; // Star pattern
            } else if ((x + frame_number) % 5 == 0 && (y + frame_number) % 7 == 0) {
                screen[y][x] = '@'; // At sign pattern
            } else {
                screen[y][x] = ' '; // Empty space
            }
        }
    }
}

void render_screen(char screen[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        printf("%.*s\n", WIDTH, screen[y]);
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

int main() {
    char screen[HEIGHT][WIDTH];

    int frame_count = 100; // Number of frames to display
    int frame_number;

    struct timespec ts;
    ts.tv_sec = 0;
    ts.tv_nsec = 100000000; // 100 milliseconds

    for (frame_number = 0; frame_number < frame_count; frame_number++) {
        clear_screen(); // Clear the terminal screen
        draw_frame(screen); // Draw the frame
        draw_rendering(screen, frame_number); // Draw the rendering
        render_screen(screen); // Render screen

        // Sleep to create a performance-critical delay
        nanosleep(&ts, NULL);
    }

    return 0;
}