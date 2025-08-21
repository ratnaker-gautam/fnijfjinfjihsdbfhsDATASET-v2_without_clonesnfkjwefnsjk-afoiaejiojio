//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20

// Color definitions
#define COLOR_BLACK   "\033[0;30m"
#define COLOR_RED     "\033[0;31m"
#define COLOR_GREEN   "\033[0;32m"
#define COLOR_YELLOW  "\033[0;33m"
#define COLOR_BLUE    "\033[0;34m"
#define COLOR_MAGENTA "\033[0;35m"
#define COLOR_CYAN    "\033[0;36m"
#define COLOR_WHITE   "\033[0;37m"
#define COLOR_RESET   "\033[0m"

// Function to clear the terminal
void clearScreen() {
    printf("\033[H\033[J");
}

// Function to draw pixel art
void drawPixelArt(char canvas[HEIGHT][WIDTH]) {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (canvas[i][j]) {
                case ' ':
                    printf("%s  %s", COLOR_RESET, COLOR_RESET);
                    break;
                case 'R':
                    printf("%s  %s", COLOR_RED, COLOR_RESET);
                    break;
                case 'G':
                    printf("%s  %s", COLOR_GREEN, COLOR_RESET);
                    break;
                case 'B':
                    printf("%s  %s", COLOR_BLUE, COLOR_RESET);
                    break;
                case 'Y':
                    printf("%s  %s", COLOR_YELLOW, COLOR_RESET);
                    break;
                case 'M':
                    printf("%s  %s", COLOR_MAGENTA, COLOR_RESET);
                    break;
                case 'C':
                    printf("%s  %s", COLOR_CYAN, COLOR_RESET);
                    break;
                case 'W':
                    printf("%s  %s", COLOR_WHITE, COLOR_RESET);
                    break;
                default:
                    printf("%s  %s", COLOR_RESET, COLOR_RESET);
            }
        }
        printf("\n");
    }
}

// Function to create a canvas for the pixel art
void createCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' '; // Initialize with 'empty' pixels
        }
    }
}

// Function to draw a rectangle
void drawRectangle(char canvas[HEIGHT][WIDTH], int x, int y, int width, int height, char color) {
    for (int i = y; i < y + height && i < HEIGHT; i++) {
        for (int j = x; j < x + width && j < WIDTH; j++) {
            if (i >= 0 && j >= 0) {
                canvas[i][j] = color;
            }
        }
    }
}

// Function to draw a smiley face
void drawSmiley(char canvas[HEIGHT][WIDTH]) {
    drawRectangle(canvas, 12, 5, 16, 10, 'Y'); // Face
    drawRectangle(canvas, 14, 7, 2, 2, 'W');   // Left Eye
    drawRectangle(canvas, 20, 7, 2, 2, 'W');   // Right Eye
    drawRectangle(canvas, 16, 10, 8, 1, 'C');  // Smile
}

// Function to save to a file
void saveToFile(char canvas[HEIGHT][WIDTH], const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening the file");
        return;
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            fputc(canvas[i][j], file);
        }
        fputc('\n', file);
    }
    fclose(file);
}

int main() {
    char canvas[HEIGHT][WIDTH];

    createCanvas(canvas);
    drawSmiley(canvas);
    drawPixelArt(canvas);

    printf("Press 's' to save the artwork as 'pixel_art.txt' or any other key to exit.\n");
    char choice = getchar();
    if (choice == 's') {
        saveToFile(canvas, "pixel_art.txt");
        printf("Art saved to pixel_art.txt\n");
    } else {
        printf("Exiting without saving.\n");
    }

    return 0;
}