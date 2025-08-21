//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 32
#define HEIGHT 16

// Define character types for pixel art
const char* PIXELS[] = {
    " ", "░", "▒", "▓", "█", "*", "o", "+", "x", "#"
};

// Function to render the pixel art.
void render_pixel_art(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%s", PIXELS[canvas[y][x]]);
        }
        printf("\n");
    }
}

// Function to generate a simple random pixel pattern.
void generate_random_art(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = rand() % (sizeof(PIXELS) / sizeof(PIXELS[0]));
        }
    }
}

// Draw a simple shape (a heart) on the canvas.
void draw_heart(char canvas[HEIGHT][WIDTH], int offset_x, int offset_y) {
    const char* heart_shape[8] = {
        "  **   **  ",
        "***********",
        " ********* ",
        "  ******   ",
        "   ****    ",
        "    **     ",
        "            ",
        "            "
    };
    
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < strlen(heart_shape[y]); x++) {
            if (heart_shape[y][x] == '*') {
                if (offset_y + y < HEIGHT && offset_x + x < WIDTH) {
                    canvas[offset_y + y][offset_x + x] = 8; // Symbol for heart
                }
            }
        }
    }
}

// Initialize the canvas
void initialize_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = 0; // Set to blank
        }
    }
}

// Main function
int main() {
    char canvas[HEIGHT][WIDTH];
    srand(time(0)); // Seed the random function

    // Initialize canvas
    initialize_canvas(canvas);

    // Generate random pixel art
    generate_random_art(canvas);

    // Draw heart shape
    draw_heart(canvas, 10, 3);
    
    // Render the pixel art
    render_pixel_art(canvas);

    // Optionally, you could save this art to a file instead of printing
    // FILE *file = fopen("pixel_art.txt", "w");
    // for (int y = 0; y < HEIGHT; y++) {
    //     for (int x = 0; x < WIDTH; x++) {
    //         fputs(PIXELS[canvas[y][x]], file);
    //     }
    //     fputs("\n", file);
    // }
    // fclose(file);

    return 0;
}