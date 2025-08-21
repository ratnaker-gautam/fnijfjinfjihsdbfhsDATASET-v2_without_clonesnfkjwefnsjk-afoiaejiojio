//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char map[HEIGHT][WIDTH];

int playerX, playerY;

int main() {
    srand(time(NULL));
    
    // Generate the map
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 100 < 20) {
                map[y][x] = '#';
            } else {
                map[y][x] = '.';
            }
        }
    }

    // Place the player
    playerX = WIDTH / 2;
    playerY = HEIGHT / 2;

    // Game loop
    while (1) {
        // Draw the map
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

        // Get player input
        char input = getchar();

        // Move the player
        switch (input) {
            case 'w':
                if (map[playerY - 1][playerX] != '#') {
                    playerY--;
                }
                break;
            case 'a':
                if (map[playerY][playerX - 1] != '#') {
                    playerX--;
                }
                break;
            case 's':
                if (map[playerY + 1][playerX] != '#') {
                    playerY++;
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