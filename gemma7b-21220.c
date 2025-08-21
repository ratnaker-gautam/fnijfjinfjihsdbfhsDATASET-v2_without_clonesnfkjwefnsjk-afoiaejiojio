//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

#define PACMAN_SIZE 5

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

Pacman pacman;

void draw_screen(void) {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                printf("O");
            } else if (x % 2 == 0 && y % 2 == 0) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void move_pacman(void) {
    switch (pacman.direction) {
        case 0:
            pacman.x++;
            break;
        case 1:
            pacman.y++;
            break;
        case 2:
            pacman.x--;
            break;
        case 3:
            pacman.y--;
            break;
    }

    if (pacman.x < 0 || pacman.x >= SCREEN_WIDTH) {
        pacman.direction = 2;
    }

    if (pacman.y < 0 || pacman.y >= SCREEN_HEIGHT) {
        pacman.direction = 1;
    }
}

int main(void) {
    pacman.x = 10;
    pacman.y = 10;
    pacman.direction = 0;

    while (1) {
        draw_screen();
        move_pacman();
        sleep(1);
    }

    return 0;
}