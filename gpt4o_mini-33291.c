//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20

void clearScreen() {
    printf("\033[H\033[J");
}

void drawSun(int x, int y) {
    // Drawing the sun symbolically
    printf("\033[%d;%dH\033[33m☼\033[0m", y, x);
}

void drawMountain(int startX, int startY) {
    // Drawing some mountains symbolically
    for (int i = 0; i < 5; i++) {
        printf("\033[%d;%dH\033[32m▲\033[0m", startY - i, startX + i);
        printf("\033[%d;%dH\033[32m▲\033[0m", startY - i, startX + 10 - i);
    }
}

void drawReflection(int startX, int startY) {
    // Creating a reflection of the mountain
    for (int i = 0; i < 5; i++) {
        printf("\033[%d;%dH\033[32m▲\033[0m", startY + i + 1, startX + i);
        printf("\033[%d;%dH\033[32m▲\033[0m", startY + i + 1, startX + 10 - i);
    }
}

void drawWater() {
    // Simulating water with wave patterns
    for (int i = 0; i < WIDTH; i++) {
        if (i % 2 == 0) {
            printf("\033[%d;%dH\033[34m~\033[0m", HEIGHT - 1, i);
        }
    }
}

void drawScene() {
    // Clear the screen
    clearScreen();

    // Draw the scene elements
    drawSun(5, 2);
    drawMountain(10, 10);
    drawReflection(10, 10);
    drawWater();
}

int main() {
    while (1) {
        drawScene();
        fflush(stdout);
        usleep(200000); // Sleep for 200 ms for a smoother animation (if needed)

        // Optional: Slow the sun down to create an animated effect
        // Here we can clear, move the sun, and redraw it
        // This animation part can be made more complex based on your requirements
    }

    return 0;
}