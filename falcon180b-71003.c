//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256

// Function to generate a random color
int getRandomColor() {
    return rand() % MAX_COLORS;
}

// Function to set a pixel
void setPixel(int x, int y, int color) {
    printf("%d,%d:%d\n", x, y, color);
}

// Function to generate a random shape
void generateShape(int x, int y, int width, int height, int color) {
    int shapeType = rand() % 4; // 0 = circle, 1 = square, 2 = triangle, 3 = diamond

    switch (shapeType) {
        case 0: // circle
            for (int i = 0; i < height; i++) {
                for (int j = 0; j < width; j++) {
                    int distance = sqrt(pow(i - height / 2, 2) + pow(j - width / 2, 2));
                    if (distance <= height / 2) {
                        setPixel(x + j, y + i, color);
                    }
                }
            }
            break;
        case 1: // square
            for (int i = 0; i < height; i++) {
                for (int j = 0; j < width; j++) {
                    setPixel(x + j, y + i, color);
                }
            }
            break;
        case 2: // triangle
            for (int i = 0; i < height; i++) {
                for (int j = 0; j < width / 2; j++) {
                    setPixel(x + j, y + i, color);
                }
            }
            break;
        case 3: // diamond
            for (int i = 0; i < height; i++) {
                for (int j = 0; j < width / 2; j++) {
                    setPixel(x + j, y + i, color);
                    setPixel(x + width - j - 1, y + i, color);
                }
            }
            break;
    }
}

int main() {
    srand(time(NULL));

    printf("P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int color = getRandomColor();
            setPixel(j, i, color);
        }
    }

    return 0;
}