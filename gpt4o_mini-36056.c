//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Define the characters for different colors
char colors[] = {
    'R', // Red
    'G', // Green
    'B', // Blue
    'Y', // Yellow
    'C', // Cyan
    'M', // Magenta
    'W'  // White
};

void draw_pixel_art(char pixel_art[HEIGHT][WIDTH]) {
    printf("Pixel Art:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", pixel_art[i][j]);
        }
        printf("\n");
    }
}

void generate_pixel_art(char pixel_art[HEIGHT][WIDTH]) {
    srand(time(NULL)); // Seed for random number generation
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int random_color_index = rand() % (sizeof(colors) / sizeof(colors[0]));
            pixel_art[i][j] = colors[random_color_index];
        }
    }
}

void create_frame(char pixel_art[HEIGHT][WIDTH], int frame_width, int frame_height) {
    // Create a border around the pixel art
    for (int i = 0; i < frame_height; i++) {
        for (int j = 0; j < frame_width; j++) {
            if (i == 0 || i == frame_height - 1 || j == 0 || j == frame_width - 1) {
                printf("* ");
            } else if (j < WIDTH + 1 && i < HEIGHT + 1) {
                printf("%c ", pixel_art[i - 1][j - 1]);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    char pixel_art[HEIGHT][WIDTH];

    generate_pixel_art(pixel_art); // Generate random pixel art
    draw_pixel_art(pixel_art); // Display pixel art

    printf("\nPixel Art with Frame:\n");
    create_frame(pixel_art, WIDTH + 2, HEIGHT + 2); // Create a frame around the pixel art

    return 0;
}