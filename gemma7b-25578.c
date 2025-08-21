//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20

typedef struct Pacman {
    int x, y, direction, speed, lives;
} Pacman;

void drawMap(Pacman pac) {
    system("clear");
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == pac.x && y == pac.y) {
                printf("P ");
            } else if (x == pac.x && y == pac.y - 1) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void movePacman(Pacman *pac) {
    switch (pac->direction) {
        case 0:
            pac->y--;
            break;
        case 1:
            pac->x++;
            break;
        case 2:
            pac->y++;
            break;
        case 3:
            pac->x--;
            break;
    }
}

int main() {
    Pacman pac;
    pac.x = pac.y = 5;
    pac.direction = 1;
    pac.speed = 1;
    pac.lives = 3;

    while (pac.lives > 0) {
        drawMap(pac);

        movePacman(&pac);

        if (pac.x >= MAP_SIZE - 1 || pac.x <= 0) {
            pac.direction = (pac.direction + 1) % 4;
        }
        if (pac.y >= MAP_SIZE - 1) {
            pac.lives--;
        }
    }

    return 0;
}