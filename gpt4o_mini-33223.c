//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef enum { EMPTY, FILLED } Pixel;

void initialize_canvas(Pixel canvas[HEIGHT][WIDTH]);
void draw_smiley(Pixel canvas[HEIGHT][WIDTH]);
void print_canvas(Pixel canvas[HEIGHT][WIDTH]);
void randomize_canvas_color(Pixel canvas[HEIGHT][WIDTH]);

int main() {
    Pixel canvas[HEIGHT][WIDTH];
    
    // Seed the random number generator
    srand(time(NULL));

    initialize_canvas(canvas);
    draw_smiley(canvas);
    randomize_canvas_color(canvas);
    print_canvas(canvas);

    return 0;
}

void initialize_canvas(Pixel canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = EMPTY;
        }
    }
}

void draw_smiley(Pixel canvas[HEIGHT][WIDTH]) {
    // Draw a simple smiley face
    // Eyes
    canvas[2][6] = FILLED; // Left eye
    canvas[2][13] = FILLED; // Right eye

    // Smile
    for (int x = 5; x <= 14; x++) {
        if (x % 2 == 0 && x <= 10) {
            canvas[6][x] = FILLED;
        } else if(x % 2 != 0 && x <= 10) {
            canvas[7][x] = FILLED;
        }
    }

    // Face outline
    for (int x = 3; x < 17; x++) {
        canvas[1][x] = FILLED; // Top
        canvas[8][x] = FILLED; // Bottom
    }
    for (int y = 1; y <= 8; y++) {
        canvas[y][3] = FILLED; // Left
        canvas[y][16] = FILLED; // Right
    }

    // Fill corners
    canvas[1][3] = FILLED;
    canvas[1][16] = FILLED;
    canvas[8][3] = FILLED;
    canvas[8][16] = FILLED;
}

void randomize_canvas_color(Pixel canvas[HEIGHT][WIDTH]) {
    // Randomly decide to fill random pixels
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 10 < 2) { // About a 20% chance to fill
                canvas[y][x] = FILLED;
            }
        }
    }
}

void print_canvas(Pixel canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (canvas[y][x] == FILLED) {
                printf("██"); // Filled Block
            } else {
                printf("  "); // Empty Space
            }
        }
        printf("\n");
    }
}