//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25
#define CHARS 10

typedef struct {
    int x, y;
} pixel;

char art[HEIGHT][WIDTH];

void generateArt(int charSetSize) {
    int i, j, charIndex;
    pixel p;

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            art[i][j] = ' ';
            p.x = j;
            p.y = i;

            if (rand() % 10 < 3) { // Set random pixels with characters
                charIndex = rand() % charSetSize;
                art[i][j] = (char) (CHARS + charIndex);
                putpixel(i, j, charIndex + 65);
            }
        }
    }

    printf("\033[2J"); // Clear console

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++)
            printf("%c", art[i][j]);
        printf("\n");
    }
}

void putpixel(int x, int y, int c) {
    if ((x < 0) || (x >= WIDTH) || (y < 0) || (y >= HEIGHT))
        return;
    art[y][x] = (char) c;
}

int main() {
    int charSetSize = 5;

    generateArt(charSetSize);

    return 0;
}