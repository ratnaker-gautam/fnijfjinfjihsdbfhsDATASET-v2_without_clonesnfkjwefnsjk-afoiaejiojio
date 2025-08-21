//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

#define LEFT_PACMAN 'P'
#define RIGHT_PACMAN 'p'
#define UP_PACMAN 'U'
#define DOWN_PACMAN 'd'

typedef struct {
    int x;
    int y;
    int direction;
} Pacman;

typedef struct {
    int x;
    int y;
} Ghost;

void draw_pacman(Pacman *pacman, int pacman_x, int pacman_y);
void draw_ghost(Ghost *ghost, int ghost_x, int ghost_y);

int main(void) {
    Pacman pacman;
    Ghost ghost;

    srand(time(0));

    pacman.x = rand() % SCREEN_WIDTH;
    pacman.y = rand() % SCREEN_HEIGHT;
    pacman.direction = LEFT_PACMAN;

    ghost.x = rand() % SCREEN_WIDTH;
    ghost.y = rand() % SCREEN_HEIGHT;

    while (1) {
        draw_pacman(&pacman, pacman.x, pacman.y);
        draw_ghost(&ghost, ghost.x, ghost.y);

        switch (pacman.direction) {
            case LEFT_PACMAN:
                pacman.x--;
                break;
            case RIGHT_PACMAN:
                pacman.x++;
                break;
            case UP_PACMAN:
                pacman.y--;
                break;
            case DOWN_PACMAN:
                pacman.y++;
                break;
        }

        if (pacman.x < 0 || pacman.x >= SCREEN_WIDTH || pacman.y < 0 || pacman.y >= SCREEN_HEIGHT) {
            pacman.direction = RIGHT_PACMAN;
        }

        if (pacman.x == ghost.x && pacman.y == ghost.y) {
            pacman.direction = LEFT_PACMAN;
            ghost.x = rand() % SCREEN_WIDTH;
            ghost.y = rand() % SCREEN_HEIGHT;
        }
    }
}

void draw_pacman(Pacman *pacman, int pacman_x, int pacman_y) {
    switch (pacman->direction) {
        case LEFT_PACMAN:
            putchar('P');
            break;
        case RIGHT_PACMAN:
            putchar('p');
            break;
        case UP_PACMAN:
            putchar('U');
            break;
        case DOWN_PACMAN:
            putchar('d');
            break;
    }

    putchar('\n');
    printf("%d %d %c\n", pacman_x, pacman_y, pacman->direction);
}

void draw_ghost(Ghost *ghost, int ghost_x, int ghost_y) {
    printf("%d %d\n", ghost_x, ghost_y);
}