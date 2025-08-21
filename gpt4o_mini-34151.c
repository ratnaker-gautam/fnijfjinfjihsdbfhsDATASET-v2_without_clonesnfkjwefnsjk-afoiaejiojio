//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 32
#define HEIGHT 32

void drawHeart(char canvas[HEIGHT][WIDTH]) {
    // Initialize canvas to spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }

    // Heart shape drawing algorithm
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Use the equation for heart shape:
            // (x^2 + (y - sqrt(abs(x)))^2 - 1)^3 - x^2 * (y^3) = 0
            float xNorm = (float)(x - WIDTH / 2) / (WIDTH / 2);
            float yNorm = (float)(y - HEIGHT / 2) / (HEIGHT / 2);
            float equation = (xNorm * xNorm + (yNorm - sqrt(abs(xNorm))) * (yNorm - sqrt(abs(xNorm))) - 1);
            if (equation <= 0) {
                canvas[y][x] = '*';
            }
        }
    }
}

void drawBorder(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < WIDTH; i++) {
        canvas[0][i] = '#'; // Top border
        canvas[HEIGHT - 1][i] = '#'; // Bottom border
    }
    for (int i = 0; i < HEIGHT; i++) {
        canvas[i][0] = '#'; // Left border
        canvas[i][WIDTH - 1] = '#'; // Right border
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];

    // Draw the heart and its border
    drawHeart(canvas);
    drawBorder(canvas);

    // Print the final canvas
    printCanvas(canvas);

    // Create a romantic message
    printf("Press any key to send a virtual love letter...\n");
    getchar(); // Wait for input

    // Love letter output
    printf("\nDear Beloved,\n");
    printf("You fill my heart with warmth and joy,\n");
    printf("Like the soothing light of a thousand suns.\n");
    printf("Though miles apart, our spirits intertwine,\n");
    printf("Forever and always, you will be mine.\n");
    printf("With this heart, I send you my love, \n");
    printf("A treasure that fits like a hand in a glove.\n");
    printf("Yours eternally,\n");
    printf("A Romantic Coder.\n");

    return 0;
}