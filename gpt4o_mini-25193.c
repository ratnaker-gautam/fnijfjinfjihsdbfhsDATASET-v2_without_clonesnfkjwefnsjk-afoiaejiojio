//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}

void drawPixel(int x, int y, char pixel, char canvas[HEIGHT][WIDTH]) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = pixel;
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

void drawShape(char canvas[HEIGHT][WIDTH]) {
    // Draw a simple heart shape using ASCII characters
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if ((x - 10) * (x - 10) + (y - 8) * (y - 8) <= 25) {
                drawPixel(x, y, '*', canvas);
            } else if ((x - 30) * (x - 30) + (y - 8) * (y - 8) <= 25) {
                drawPixel(x, y, '*', canvas);
            } else if ((x - 20) * (x - 20) + (y - 10) * (y - 10) <= 36) {
                drawPixel(x, y, '*', canvas);
            }
        }
    }
}

void randomizeColors( char *colors, int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = colors[i];
        colors[i] = colors[j];
        colors[j] = temp;
    }
}

char getRandomColor(char *colors) {
    return colors[rand() % 7]; // Random color from the palette
}

void fillCanvas(char canvas[HEIGHT][WIDTH], char fillChar) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = fillChar;
        }
    }
}

int main() {
    srand(time(NULL));

    char canvas[HEIGHT][WIDTH];
    char colors[] = {'*', '#', '@', '%', '-', '+', '.'};
    
    fillCanvas(canvas, ' ');
    
    clearScreen();
    drawShape(canvas);
    
    // Randomize color fill
    randomizeColors(colors, sizeof(colors));
    
    // Insert a border with random colors
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                canvas[y][x] = getRandomColor(colors);
            }
        }
    }
    
    printCanvas(canvas);

    printf("Press Enter to exit...");
    getchar(); // Wait for user input to exit
    return 0;
}