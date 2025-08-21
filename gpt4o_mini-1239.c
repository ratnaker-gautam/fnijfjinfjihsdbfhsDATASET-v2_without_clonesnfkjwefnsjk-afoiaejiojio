//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define PIXEL 'X'
#define SPACE ' '

void clear_screen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

void draw_pixel_art(char art[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", art[y][x]);
        }
        printf("\n");
    }
}

void generate_smiley_face(char art[HEIGHT][WIDTH]) {
    // Initialize the pixel art with spaces
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            art[y][x] = SPACE;
        }
    }

    // Draw the face outline
    for (int x = 0; x < WIDTH; x++) {
        art[1][x] = PIXEL; // Top
        art[8][x] = PIXEL; // Bottom
    }
    for (int y = 1; y < HEIGHT-1; y++) {
        art[y][0] = PIXEL; // Left
        art[y][WIDTH-1] = PIXEL; // Right
    }

    // Draw eyes
    art[3][6] = PIXEL; // Left Eye
    art[3][13] = PIXEL; // Right Eye

    // Draw smile
    for (int x = 5; x <= 15; x++) {
        art[5][x] = PIXEL; // Smile line
    }
    art[5][9] = SPACE; // Gap in the smile
    art[5][10] = SPACE; // Gap in the smile
}

void animate_art(char art[HEIGHT][WIDTH], int frames) {
    for (int frame = 0; frame < frames; frame++) {
        clear_screen();
        draw_pixel_art(art);
        usleep(500000); // Sleep for half a second
    }
}

int main() {
    char pixel_art[HEIGHT][WIDTH];

    generate_smiley_face(pixel_art);
    animate_art(pixel_art, 10);

    return 0;
}