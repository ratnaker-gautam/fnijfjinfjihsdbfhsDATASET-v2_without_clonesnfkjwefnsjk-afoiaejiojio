//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 16
#define HEIGHT 16

void draw_pixel(int x, int y, char color);
void generate_art();
void display_art(char art[HEIGHT][WIDTH]);
char get_random_color();

int main() {
    srand(time(NULL));
    generate_art();
    return 0;
}

// Function to generate and display pixel art
void generate_art() {
    char art[HEIGHT][WIDTH];

    // Initialize art with random colors
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            art[y][x] = get_random_color();
        }
    }

    // Display the generated art
    display_art(art);
}

// Function to display the art in console
void display_art(char art[HEIGHT][WIDTH]) {
    printf("Pixel Art:\n");
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            draw_pixel(x, y, art[y][x]);
        }
        printf("\n");
    }
}

// Function to draw a pixel depending on its color
void draw_pixel(int x, int y, char color) {
    switch (color) {
        case 'R': printf("🟥"); break; // Red
        case 'G': printf("🟩"); break; // Green
        case 'B': printf("🟦"); break; // Blue
        case 'Y': printf("🟨"); break; // Yellow
        case 'P': printf("🟪"); break; // Purple
        case 'C': printf("🟧"); break; // Cyan
        case 'K': printf("⬛"); break; // Black
        case 'W': printf("⬜"); break; // White
        default: printf("  "); break; // Empty pixel
    }
}

// Function to get a random color character
char get_random_color() {
    char colors[] = {'R', 'G', 'B', 'Y', 'P', 'C', 'K', 'W'};
    return colors[rand() % 8];
}