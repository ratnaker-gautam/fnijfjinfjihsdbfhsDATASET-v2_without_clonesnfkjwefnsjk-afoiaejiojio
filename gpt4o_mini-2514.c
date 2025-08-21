//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

// Define image dimensions
#define WIDTH 32
#define HEIGHT 32

// Define colors using ANSI escape codes
#define COLOR_BLACK   "\033[0;30m"
#define COLOR_RED     "\033[0;31m"
#define COLOR_GREEN   "\033[0;32m"
#define COLOR_YELLOW  "\033[0;33m"
#define COLOR_BLUE    "\033[0;34m"
#define COLOR_MAGENTA "\033[0;35m"
#define COLOR_CYAN    "\033[0;36m"
#define COLOR_WHITE   "\033[0;37m"
#define COLOR_RESET   "\033[0m"

typedef struct {
    int r;
    int g;
    int b;
} Color;

// Function prototypes
void initializeCanvas(char canvas[HEIGHT][WIDTH]);
void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, Color color);
void drawShape(char canvas[HEIGHT][WIDTH], int shape);
void displayCanvas(char canvas[HEIGHT][WIDTH]);
void clearScreen();
Color getRandomColor();

int main() {
    char canvas[HEIGHT][WIDTH];
    int shape;

    srand(time(NULL));

    // Initial canvas setup
    initializeCanvas(canvas);

    printf("Welcome to the Pixel Art Generator!\n");
    printf("Choose a shape to draw:\n");
    printf("1. Random Squares\n");
    printf("2. Random Circles\n");
    printf("3. Random Triangles\n");
    printf("4. Clear Canvas\n");
    printf("5. Exit\n");

    while (true) {
        printf("Enter your choice (1-5): ");
        scanf("%d", &shape);

        if (shape == 5) {
            break;
        } else if (shape == 4) {
            initializeCanvas(canvas);
        } else if (shape >= 1 && shape <= 3) {
            drawShape(canvas, shape);
        } else {
            printf("Invalid choice, please try again.\n");
            continue;
        }

        displayCanvas(canvas);
        sleep(1);
    }

    clearScreen();
    printf("Exiting Pixel Art Generator. Goodbye!\n");
    return 0;
}

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, Color color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        // Change the pixel character based on color (for demonstration purposes)
        char pixelChar = (color.r > 200) ? 'R' : (color.g > 200) ? 'G' : (color.b > 200) ? 'B' : 'W';
        canvas[y][x] = pixelChar;
    }
}

void drawShape(char canvas[HEIGHT][WIDTH], int shape) {
    Color color = getRandomColor();
    int x, y;

    for (int i = 0; i < 10; i++) { // Draw 10 shapes
        x = rand() % WIDTH;
        y = rand() % HEIGHT;

        if (shape == 1) { // Random Squares
            for (int dx = 0; dx < 3; dx++) {
                for (int dy = 0; dy < 3; dy++) {
                    drawPixel(canvas, x + dx, y + dy, color);
                }
            }
        } else if (shape == 2) { // Random Circles
            for (int dx = -2; dx <= 2; dx++) {
                for (int dy = -2; dy <= 2; dy++) {
                    if (dx * dx + dy * dy <= 4) {
                        drawPixel(canvas, x + dx, y + dy, color);
                    }
                }
            }
        } else if (shape == 3) { // Random Triangles
            for (int dx = -2; dx <= 2; dx++) {
                drawPixel(canvas, x + dx, y + 2 - abs(dx), color);
            }
        }
    }
}

void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            char pixelChar = canvas[i][j];
            if (pixelChar == 'R') {
                printf(COLOR_RED "■" COLOR_RESET);
            } else if (pixelChar == 'G') {
                printf(COLOR_GREEN "■" COLOR_RESET);
            } else if (pixelChar == 'B') {
                printf(COLOR_BLUE "■" COLOR_RESET);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void clearScreen() {
    printf("\033[H\033[J");
}

Color getRandomColor() {
    Color color;
    color.r = rand() % 256; // Random value between 0-255
    color.g = rand() % 256;
    color.b = rand() % 256;
    return color;
}