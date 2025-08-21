//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
    int x;
    int y;
    bool alive;
} Pacman;

typedef struct {
    int x;
    int y;
    bool alive;
} Food;

typedef struct {
    int x;
    int y;
    bool alive;
    bool eaten;
} Ghost;

void move_pacman(Pacman *pacman) {
    int dx = 1, dy = 0;
    if (pacman->alive) {
        if (pacman->x == 1 && pacman->y == 2) {
            dx = -1;
        } else if (pacman->x == 2 && pacman->y == 1) {
            dx = -1;
        } else if (pacman->x == 2 && pacman->y == 3) {
            dy = -1;
        } else if (pacman->x == 3 && pacman->y == 2) {
            dy = -1;
        } else if (pacman->x == 3 && pacman->y == 1) {
            dy = -1;
        } else if (pacman->x == 1 && pacman->y == 3) {
            dx = -1;
        } else if (pacman->x == 3 && pacman->y == 2) {
            dx = 1;
        } else if (pacman->x == 2 && pacman->y == 3) {
            dy = 1;
        } else if (pacman->x == 3 && pacman->y == 1) {
            dy = 1;
        } else if (pacman->x == 1 && pacman->y == 2) {
            dx = 1;
        } else if (pacman->x == 2 && pacman->y == 1) {
            dx = 1;
        }
        pacman->x += dx;
        pacman->y += dy;
    }
}

void update_food(Food *food, Ghost *ghost) {
    if (food->alive && ghost->alive && ghost->y == food->y && ghost->x == food->x) {
        printf("Ghost ate food!\n");
        food->alive = false;
        ghost->eaten = true;
    }
}

void move_ghost(Ghost *ghost) {
    int dx = 0, dy = 0;
    if (ghost->alive) {
        if (ghost->x == 1 && ghost->y == 2) {
            dx = -1;
        } else if (ghost->x == 2 && ghost->y == 1) {
            dx = -1;
        } else if (ghost->x == 2 && ghost->y == 3) {
            dy = -1;
        } else if (ghost->x == 3 && ghost->y == 2) {
            dy = -1;
        } else if (ghost->x == 3 && ghost->y == 1) {
            dy = -1;
        } else if (ghost->x == 1 && ghost->y == 3) {
            dx = -1;
        } else if (ghost->x == 3 && ghost->y == 2) {
            dx = 1;
        } else if (ghost->x == 2 && ghost->y == 3) {
            dy = 1;
        } else if (ghost->x == 3 && ghost->y == 1) {
            dy = 1;
        } else if (ghost->x == 1 && ghost->y == 2) {
            dx = 1;
        } else if (ghost->x == 2 && ghost->y == 1) {
            dx = 1;
        }
        ghost->x += dx;
        ghost->y += dy;
    }
}

void update_ghost(Ghost *ghost) {
    if (ghost->eaten) {
        printf("Ghost died!\n");
        ghost->alive = false;
        ghost->eaten = false;
    }
}

int main() {
    srand(time(NULL));

    Pacman pacman = {1, 2, true};
    Food food = {3, 1, true};
    Ghost ghost = {2, 1, true, false};

    while (pacman.alive && food.alive) {
        move_pacman(&pacman);
        move_ghost(&ghost);

        update_food(&food, &ghost);
        update_ghost(&ghost);

        printf("Pacman: (%d, %d)\n", pacman.x, pacman.y);
        printf("Food: (%d, %d)\n", food.x, food.y);
        printf("Ghost: (%d, %d)\n", ghost.x, ghost.y);
        printf("\n");

        sleep(1);
    }

    return 0;
}