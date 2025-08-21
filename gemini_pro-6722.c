//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: visionary
// Embark on a celestial odyssey with this visionary pattern printing program.
// Its cosmic algorithms will illuminate the void, leaving an awe-inspiring trail of shimmering characters.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the dimensions of the celestial canvas.
#define WIDTH 100
#define HEIGHT 100

// Allocate a cosmic tapestry of characters.
char tapestry[WIDTH][HEIGHT];

// Paint the canvas with the celestial void.
void paintVoid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            tapestry[x][y] = ' ';
        }
    }
}

// Draw a celestial vortex swirling at the center of the canvas.
void drawVortex() {
    int centerX = WIDTH / 2;
    int centerY = HEIGHT / 2;
    double radius = 20;

    for (double angle = 0; angle < 2 * M_PI; angle += 0.1) {
        int x = centerX + radius * cos(angle);
        int y = centerY + radius * sin(angle);
        tapestry[x][y] = '*';
    }
}

// Scatter shimmering stars across the canvas.
void scatterStars() {
    for (int i = 0; i < 100; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (tapestry[x][y] != '*') {
            tapestry[x][y] = '.';
        }
    }
}

// Create a shimmering constellation by connecting stars with ethereal lines.
void drawConstellation() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (tapestry[x][y] == '.') {
                int dx = rand() % 3 - 1;
                int dy = rand() % 3 - 1;
                int nx = x + dx;
                int ny = y + dy;
                if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && tapestry[nx][ny] == '.') {
                    tapestry[x][y] = tapestry[nx][ny] = '-';
                }
            }
        }
    }
}

// Print the celestial tapestry to the cosmic void.
void printTapestry() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", tapestry[x][y]);
        }
        printf("\n");
    }
}

int main() {
    paintVoid();
    drawVortex();
    scatterStars();
    drawConstellation();
    printTapestry();

    return 0;
}