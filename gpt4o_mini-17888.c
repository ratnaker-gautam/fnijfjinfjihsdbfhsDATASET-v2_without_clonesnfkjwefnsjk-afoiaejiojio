//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    char character;
    int color;  // Color code (not used here, but could be connected to ANSI colors)
} Pixel;

void initialize_image(Pixel image[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x].character = ' ';
            image[y][x].color = 0; // Default color (not used for simplicity)
        }
    }
}

void draw_pixel(Pixel image[HEIGHT][WIDTH], int x, int y, char character, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        image[y][x].character = character;
        image[y][x].color = color;
    }
}

void render_image(Pixel image[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", image[y][x].character);
        }
        printf("\n");
    }
}

void create_sample_art(Pixel image[HEIGHT][WIDTH]) {
    // Create a simple smiley face using characters
    draw_pixel(image, 5, 2, 'O', 0); // Left eye
    draw_pixel(image, 14, 2, 'O', 0); // Right eye
    draw_pixel(image, 10, 5, '_', 0); // Mouth
    draw_pixel(image, 9, 4, '^', 0);  // Left mouth corner
    draw_pixel(image, 11, 4, '^', 0); // Right mouth corner

    // Outline of the face
    for (int i = 4; i <= 10; i++) {
        draw_pixel(image, i, 1, '-', 0);
        draw_pixel(image, i, 6, '-', 0);
    }
    for (int j = 1; j <= 6; j++) {
        draw_pixel(image, 4, j, '|', 0);
        draw_pixel(image, 10, j, '|', 0);
    }
    draw_pixel(image, 4, 1, '+', 0);
    draw_pixel(image, 4, 6, '+', 0);
    draw_pixel(image, 10, 1, '+', 0);
    draw_pixel(image, 10, 6, '+', 0);
}

int main() {
    Pixel image[HEIGHT][WIDTH];
    initialize_image(image);
    create_sample_art(image);
    render_image(image);
    
    // Wait for user input to exit
    printf("Press Enter to exit...");
    getchar();
    return 0;
}