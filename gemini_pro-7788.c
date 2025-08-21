//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

char map[HEIGHT][WIDTH];
int playerX, playerY;

void generateMap() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 100 < 50) {
                map[y][x] = '#';
            } else {
                map[y][x] = '.';
            }
        }
    }
}

void placePlayer() {
    playerX = rand() % WIDTH;
    playerY = rand() % HEIGHT;
}

void printMap() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == playerX && y == playerY) {
                printf("@");
            } else {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generateMap();
    placePlayer();

    while (1) {
        printMap();

        char input = getchar();

        switch (input) {
            case 'w':
                if (map[playerY - 1][playerX] != '#') {
                    playerY--;
                }
                break;
            case 's':
                if (map[playerY + 1][playerX] != '#') {
                    playerY++;
                }
                break;
            case 'a':
                if (map[playerY][playerX - 1] != '#') {
                    playerX--;
                }
                break;
            case 'd':
                if (map[playerY][playerX + 1] != '#') {
                    playerX++;
                }
                break;
            case 'q':
                return 0;
        }
    }

    return 0;
}