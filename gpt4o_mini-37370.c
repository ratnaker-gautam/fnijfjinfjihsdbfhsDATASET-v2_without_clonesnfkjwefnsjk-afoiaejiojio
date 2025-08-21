//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20

// Color Definitions
#define COLOR_BLACK      "\x1b[30m"
#define COLOR_RED        "\x1b[31m"
#define COLOR_GREEN      "\x1b[32m"
#define COLOR_YELLOW     "\x1b[33m"
#define COLOR_BLUE       "\x1b[34m"
#define COLOR_MAGENTA    "\x1b[35m"
#define COLOR_CYAN       "\x1b[36m"
#define COLOR_WHITE      "\x1b[37m"
#define COLOR_RESET      "\x1b[0m"

// Pixel Art Structure
typedef struct {
    char character;
    const char *color;
} Pixel;

// Function Prototypes
void initializeCanvas(Pixel canvas[HEIGHT][WIDTH]);
void drawPixel(Pixel canvas[HEIGHT][WIDTH], int x, int y, char character, const char *color);
void displayCanvas(Pixel canvas[HEIGHT][WIDTH]);
void clearCanvas(Pixel canvas[HEIGHT][WIDTH]);

int main() {
    Pixel canvas[HEIGHT][WIDTH];
    initializeCanvas(canvas);

    // Create a smiley face
    drawPixel(canvas, 10, 5, 'O', COLOR_YELLOW);
    drawPixel(canvas, 9, 5, ' ', COLOR_RESET);
    drawPixel(canvas, 11, 5, 'O', COLOR_YELLOW);
    drawPixel(canvas, 10, 6, '_', COLOR_YELLOW);
    drawPixel(canvas, 10, 7, '/', COLOR_YELLOW);
    drawPixel(canvas, 9, 7, '|', COLOR_YELLOW);
    drawPixel(canvas, 11, 7, '|', COLOR_YELLOW);
    drawPixel(canvas, 10, 8, '\\', COLOR_YELLOW);

    // Add background (optional)
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (canvas[i][j].character == 0) {
                canvas[i][j].character = ' ';
                canvas[i][j].color = COLOR_RESET;
            }
        }
    }

    displayCanvas(canvas);
    return 0;
}

void initializeCanvas(Pixel canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j].character = 0;
            canvas[i][j].color = COLOR_RESET;
        }
    }
}

void drawPixel(Pixel canvas[HEIGHT][WIDTH], int x, int y, char character, const char *color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x].character = character;
        canvas[y][x].color = color;
    }
}

void displayCanvas(Pixel canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%s%c", canvas[i][j].color, canvas[i][j].character);
        }
        printf("\n");
    }
    printf(COLOR_RESET); // Reset color after drawing
}