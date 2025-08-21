//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Cyberpunk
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
            if (rand() % 100 < 20) {
                map[y][x] = '#';
            } else {
                map[y][x] = '.';
            }
        }
    }

    playerX = rand() % WIDTH;
    playerY = rand() % HEIGHT;
    map[playerY][playerX] = '@';
}

void printMap() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

void movePlayer(int dx, int dy) {
    if (map[playerY + dy][playerX + dx] != '#') {
        map[playerY][playerX] = '.';
        playerX += dx;
        playerY += dy;
        map[playerY][playerX] = '@';
    }
}

int main() {
    srand(time(NULL));
    generateMap();

    while (1) {
        printMap();

        char input = getchar();
        switch (input) {
            case 'w':
                movePlayer(0, -1);
                break;
            case 's':
                movePlayer(0, 1);
                break;
            case 'a':
                movePlayer(-1, 0);
                break;
            case 'd':
                movePlayer(1, 0);
                break;
            case 'q':
                return 0;
        }
    }

    return 0;
}