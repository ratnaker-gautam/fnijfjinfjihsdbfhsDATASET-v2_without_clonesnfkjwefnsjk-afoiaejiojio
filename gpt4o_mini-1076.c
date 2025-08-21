//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 16
#define HEIGHT 16

typedef struct {
    char symbol;
    int color; // using integer to represent color
} Pixel;

// Function prototypes
void initializeCanvas(Pixel canvas[HEIGHT][WIDTH]);
void printCanvas(Pixel canvas[HEIGHT][WIDTH]);
void drawPixel(Pixel canvas[HEIGHT][WIDTH], int x, int y, char symbol, int color);
void generateRandomArt(Pixel canvas[HEIGHT][WIDTH]);
void clearCanvas(Pixel canvas[HEIGHT][WIDTH]);

int main() {
    Pixel canvas[HEIGHT][WIDTH];

    // Initialize random seed
    srand(time(NULL));

    // Initialize the canvas
    initializeCanvas(canvas);

    // Generate random art
    generateRandomArt(canvas);

    // Print the canvas
    printCanvas(canvas);

    return 0;
}

void initializeCanvas(Pixel canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x].symbol = '.';
            canvas[y][x].color = 0; // default color
        }
    }
}

void printCanvas(Pixel canvas[HEIGHT][WIDTH]) {
    printf("\033[0;0H"); // Move cursor to the top left of terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("\x1b[38;5;%dm%c\x1b[0m", canvas[y][x].color, canvas[y][x].symbol);
        }
        printf("\n");
    }
    printf("\n");
}

void drawPixel(Pixel canvas[HEIGHT][WIDTH], int x, int y, char symbol, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x].symbol = symbol;
        canvas[y][x].color = color;
    }
}

void generateRandomArt(Pixel canvas[HEIGHT][WIDTH]) {
    const char symbols[] = {'#', '@', '*', '+', '=', '-'};
    const int numSymbols = sizeof(symbols) / sizeof(symbols[0]);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            char randomSymbol = symbols[rand() % numSymbols];
            int randomColor = rand() % 256; // 256 colors in ANSI
            drawPixel(canvas, x, y, randomSymbol, randomColor);
        }
    }
}

void clearCanvas(Pixel canvas[HEIGHT][WIDTH]) {
    initializeCanvas(canvas);
}