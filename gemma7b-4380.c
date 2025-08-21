//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: happy
#include <stdlib.h>
#include <stdio.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

int main() {
    int map[MAP_SIZE][MAP_SIZE] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    int pacman_x = 0;
    int pacman_y = 0;

    int direction = 1;

    while (1) {
        system("clear");

        for (int y = 0; y < MAP_SIZE; y++) {
            for (int x = 0; x < MAP_SIZE; x++) {
                if (map[y][x] == 1) {
                    printf("O ");
                } else if (pacman_x == x && pacman_y == y) {
                    printf("P ");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        switch (direction) {
            case 1:
                pacman_x++;
                break;
            case 2:
                pacman_y++;
                break;
            case 3:
                pacman_x--;
                break;
            case 4:
                pacman_y--;
                break;
        }

        if (map[pacman_y][pacman_x] == 1) {
            direction = 0;
        }

        if (direction == 0) {
            printf("Game Over!");
            break;
        }

        sleep(0.1);
    }

    return 0;
}