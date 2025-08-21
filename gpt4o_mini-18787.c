//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = '.';
        }
    }
}

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char pixelChar) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = pixelChar;
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", canvas[i][j]);
        }
        printf("\n");
    }
}

void drawSquare(char canvas[HEIGHT][WIDTH], int x, int y, int size, char pixelChar) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            drawPixel(canvas, x + j, y + i, pixelChar);
        }
    }
}

void drawLine(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2, char pixelChar) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int step = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    float xIncrement = dx / (float) step;
    float yIncrement = dy / (float) step;
    float x = x1;
    float y = y1;

    for (int i = 0; i <= step; i++) {
        drawPixel(canvas, (int) x, (int) y, pixelChar);
        x += xIncrement;
        y += yIncrement;
    }
}

void drawCircle(char canvas[HEIGHT][WIDTH], int centerX, int centerY, int radius, char pixelChar) {
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius) {
                drawPixel(canvas, centerX + x, centerY + y, pixelChar);
            }
        }
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    clearCanvas(canvas);

    int option;
    printf("Pixel Art Generator\n");
    printf("Choose an option:\n");
    printf("1. Draw Square\n");
    printf("2. Draw Line\n");
    printf("3. Draw Circle\n");
    printf("Enter your choice (1-3): ");
    scanf("%d", &option);

    int x, y, size;
    char pixelChar;

    switch (option) {
        case 1:
            printf("Enter x, y for the top-left corner of the square: ");
            scanf("%d %d", &x, &y);
            printf("Enter size of the square: ");
            scanf("%d", &size);
            printf("Enter character to draw: ");
            scanf(" %c", &pixelChar);
            drawSquare(canvas, x, y, size, pixelChar);
            break;
        case 2:
            int x2, y2;
            printf("Enter starting point x1, y1: ");
            scanf("%d %d", &x, &y);
            printf("Enter ending point x2, y2: ");
            scanf("%d %d", &x2, &y2);
            printf("Enter character to draw: ");
            scanf(" %c", &pixelChar);
            drawLine(canvas, x, y, x2, y2, pixelChar);
            break;
        case 3:
            printf("Enter center x, y for the circle: ");
            scanf("%d %d", &x, &y);
            printf("Enter radius of the circle: ");
            scanf("%d", &size);
            printf("Enter character to draw: ");
            scanf(" %c", &pixelChar);
            drawCircle(canvas, x, y, size, pixelChar);
            break;
        default:
            printf("Invalid option!\n");
            return 1;
    }

    printf("Here is your pixel art:\n");
    printCanvas(canvas);
    return 0;
}