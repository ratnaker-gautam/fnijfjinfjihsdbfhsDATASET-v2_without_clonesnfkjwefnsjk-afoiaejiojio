//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20

char canvas[HEIGHT][WIDTH];
char colors[8] = {' ', '*', '#', '@', '%', '=', '+', '-'};

void initializeCanvas() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';  // Fill the canvas with spaces
        }
    }
}

void displayCanvas() {
    printf("\033[H\033[J"); // Clear the screen
    printf("Pixel Art:\n\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(" %c ", canvas[i][j]);
        }
        printf("\n");
    }
}

void drawPixel(int x, int y, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = colors[color % 8]; // Cycle through colors
    }
}

void generatePattern() {
    int colorChoice = 0;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            colorChoice = (i + j) % 8; // Color based on position
            drawPixel(j, i, colorChoice);
        }
    }
}

void saveCanvasToPPM(const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        perror("Error opening file for writing");
        return;
    }
    fprintf(f, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int color = canvas[i][j] - ' '; // Map character to a color
            int r = color * 32; // Simple way to vary colors
            int g = color * 64;
            int b = color * 128;
            fprintf(f, "%d %d %d ", r > 255 ? 255 : r, g > 255 ? 255 : g, b > 255 ? 255 : b);
        }
        fprintf(f, "\n");
    }
    fclose(f);
}

int main() {
    initializeCanvas();
    generatePattern();
    displayCanvas();
    
    saveCanvasToPPM("pixel_art.ppm");
    printf("Canvas saved to pixel_art.ppm\n");

    return 0;
}