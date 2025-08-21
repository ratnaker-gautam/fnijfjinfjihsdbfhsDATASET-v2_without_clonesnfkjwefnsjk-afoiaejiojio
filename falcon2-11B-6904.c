//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct {
    int x, y;
} point;

typedef struct {
    point pacman;
    point food;
    point ghosts[3];
} game;

void draw(game g);
void move_pacman(game g);
void move_ghosts(game g);
void move_food(game g);

int main()
{
    srand(time(NULL));
    game g;
    g.pacman.x = rand() % WIDTH;
    g.pacman.y = rand() % HEIGHT;
    g.food.x = rand() % WIDTH;
    g.food.y = rand() % HEIGHT;
    for (int i = 0; i < 3; i++) {
        g.ghosts[i].x = rand() % WIDTH;
        g.ghosts[i].y = rand() % HEIGHT;
    }

    while (1) {
        draw(g);
        move_pacman(g);
        move_ghosts(g);
        move_food(g);
        if (is_ghost_eating(g)) {
            break;
        }
    }

    return 0;
}

void draw(game g)
{
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == g.pacman.x && j == g.pacman.y) {
                printf(" *");
            } else if (i == g.food.x && j == g.food.y) {
                printf("!");
            } else if (i == g.ghosts[0].x && j == g.ghosts[0].y) {
                printf(" o");
            } else if (i == g.ghosts[1].x && j == g.ghosts[1].y) {
                printf(" x");
            } else if (i == g.ghosts[2].x && j == g.ghosts[2].y) {
                printf(" +");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void move_pacman(game g)
{
    if (g.pacman.x == 0 || g.pacman.x == WIDTH - 1 || g.pacman.y == 0 || g.pacman.y == HEIGHT - 1) {
        g.pacman.x = rand() % WIDTH;
        g.pacman.y = rand() % HEIGHT;
    } else {
        if (g.pacman.x == g.food.x && g.pacman.y == g.food.y) {
            g.food.x = rand() % WIDTH;
            g.food.y = rand() % HEIGHT;
        }
        g.pacman.x = (g.pacman.x + 1) % WIDTH;
        g.pacman.y = (g.pacman.y + 1) % HEIGHT;
    }
}

void move_ghosts(game g)
{
    for (int i = 0; i < 3; i++) {
        if (g.ghosts[i].x == g.pacman.x && g.ghosts[i].y == g.pacman.y) {
            g.ghosts[i].x = rand() % WIDTH;
            g.ghosts[i].y = rand() % HEIGHT;
        } else {
            g.ghosts[i].x = (g.ghosts[i].x + 1) % WIDTH;
            g.ghosts[i].y = (g.ghosts[i].y + 1) % HEIGHT;
        }
    }
}

void move_food(game g)
{
    g.food.x = (g.food.x + 1) % WIDTH;
    g.food.y = (g.food.y + 1) % HEIGHT;
}

int is_ghost_eating(game g)
{
    for (int i = 0; i < 3; i++) {
        if (g.ghosts[i].x == g.pacman.x && g.ghosts[i].y == g.pacman.y) {
            return 1;
        }
    }
    return 0;
}