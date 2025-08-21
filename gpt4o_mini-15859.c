//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

void initializeCanvas(char canvas[HEIGHT][WIDTH]);
void drawShockedFace(char canvas[HEIGHT][WIDTH]);
void printCanvas(char canvas[HEIGHT][WIDTH]);

int main() {
    char canvas[HEIGHT][WIDTH];

    initializeCanvas(canvas);
    drawShockedFace(canvas);
    printCanvas(canvas);

    return 0;
}

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' '; // Fill with empty space
        }
    }
}

void drawShockedFace(char canvas[HEIGHT][WIDTH]) {
    // Drawing the shocked face pixel art using ASCII
    canvas[2][8] = 'O'; // Left eye
    canvas[2][11] = 'O'; // Right eye
    canvas[4][9] = '_'; // Mouth Upper part
    canvas[5][9] = ' '; // Mouth Lower part space
    canvas[5][10] = 'O'; // Mouth Lower left part
    canvas[5][8] = 'O'; // Mouth Lower right part
    // Drawing facial outline
    for (int i = 0; i < 8; i++) {
        canvas[1][i + 5] = '*';
        canvas[6][i + 5] = '*'; // base of the face
    }
    for (int j = 1; j < 5; j++) {
        canvas[j + 1][5] = '*';
        canvas[j + 1][12] = '*'; // sides of the face
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
        usleep(200000); // Adding delay for a shocked effect in the display
    }
}