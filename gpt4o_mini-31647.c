//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 16

void drawPixel(int x, int y, char color, char canvas[HEIGHT][WIDTH]) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;
    }
}

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (canvas[i][j] == ' ') {
                printf("  ");
            } else {
                printf("%c ", canvas[i][j]);
            }
        }
        printf("\n");
    }
}

char randomColor() {
    char colors[] = {'@', '#', '%', '=', '+', '*', ':', '-', '.', ' '};
    return colors[rand() % 10];
}

void generateFractal(int x, int y, int size, char color, char canvas[HEIGHT][WIDTH]) {
    if (size <= 0) return;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            drawPixel(x + i, y + j, color, canvas);
        }
    }

    int newSize = size / 2;
    generateFractal(x - newSize, y - newSize, newSize, randomColor(), canvas);
    generateFractal(x + size, y - newSize, newSize, randomColor(), canvas);
    generateFractal(x - newSize, y + size, newSize, randomColor(), canvas);
    generateFractal(x + size, y + size, newSize, randomColor(), canvas);
}

void displaySpinningEffect(char canvas[HEIGHT][WIDTH]) {
    struct timespec ts;
    ts.tv_sec = 0;
    ts.tv_nsec = 200000000; // 0.2 seconds

    for (int j = 0; j < 10; j++) {
        char color = randomColor();
        clearCanvas(canvas);
        generateFractal(WIDTH / 2, HEIGHT / 2, 8, color, canvas);
        printCanvas(canvas);
        nanosleep(&ts, NULL);
    }
}

int main() {
    srand(time(NULL));
    char canvas[HEIGHT][WIDTH];

    clearCanvas(canvas);
    printf("\033[2J");  // Clear the terminal screen
    printf("\033[H");   // Move the cursor to the top left

    printf("Generating Mind-Bending Pixel Art...\n");
    displaySpinningEffect(canvas);
    
    return 0;
}