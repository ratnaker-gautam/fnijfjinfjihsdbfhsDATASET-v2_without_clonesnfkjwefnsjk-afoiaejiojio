//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PLAYERS 4
#define MAX_COLOR 255

typedef struct {
    int x;
    int y;
    int color;
} Pixel;

int playerColors[NUM_PLAYERS];

void initColors() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        playerColors[i] = rand() % MAX_COLOR;
    }
}

void drawPixel(Pixel pixel) {
    int x = pixel.x;
    int y = pixel.y;
    int color = pixel.color;

    int offset = (y * WIDTH + x) * 3;

    int red = color >> 16 & 0xff;
    int green = color >> 8 & 0xff;
    int blue = color & 0xff;

    printf("%.2x%.2x%.2x", red, green, blue);
}

void drawImage(Pixel pixels[], int numPixels) {
    for (int i = 0; i < numPixels; i++) {
        drawPixel(pixels[i]);
    }
}

void main() {
    srand(time(NULL));
    initColors();

    Pixel imagePixels[WIDTH * HEIGHT];

    int numPlayers = NUM_PLAYERS;
    int numPixelsPerPlayer = WIDTH * HEIGHT / numPlayers;

    for (int i = 0; i < numPlayers; i++) {
        int startX = i * (WIDTH / numPlayers);
        int endX = (i + 1) * (WIDTH / numPlayers) - 1;
        int startY = 0;
        int endY = HEIGHT - 1;

        for (int x = startX; x <= endX; x++) {
            for (int y = startY; y <= endY; y++) {
                int pixelX = x * WIDTH + y;
                imagePixels[pixelX].x = x;
                imagePixels[pixelX].y = y;
                imagePixels[pixelX].color = playerColors[i];
            }
        }
    }

    drawImage(imagePixels, WIDTH * HEIGHT);
}