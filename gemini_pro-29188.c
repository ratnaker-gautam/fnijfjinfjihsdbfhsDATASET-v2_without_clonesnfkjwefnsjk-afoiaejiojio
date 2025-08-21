//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31

typedef struct {
    int x;
    int y;
} Point;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

typedef struct {
    Point pos;
    Direction dir;
} PacMan;

typedef struct {
    Point pos;
    Direction dir;
} Ghost;

Ghost ghosts[4];
PacMan pacman;
char grid[WIDTH][HEIGHT];

void initGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = ' ';
        }
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[j][i]);
        }
        printf("\n");
    }
}

void initPacMan() {
    pacman.pos.x = WIDTH / 2;
    pacman.pos.y = HEIGHT / 2;
    pacman.dir = RIGHT;
}

void initGhosts() {
    for (int i = 0; i < 4; i++) {
        ghosts[i].pos.x = rand() % WIDTH;
        ghosts[i].pos.y = rand() % HEIGHT;
        ghosts[i].dir = rand() % 4;
    }
}

void movePacMan() {
    switch (pacman.dir) {
        case UP:
            pacman.pos.y--;
            break;
        case DOWN:
            pacman.pos.y++;
            break;
        case LEFT:
            pacman.pos.x--;
            break;
        case RIGHT:
            pacman.pos.x++;
            break;
    }

    if (pacman.pos.x < 0) {
        pacman.pos.x = WIDTH - 1;
    } else if (pacman.pos.x >= WIDTH) {
        pacman.pos.x = 0;
    }

    if (pacman.pos.y < 0) {
        pacman.pos.y = HEIGHT - 1;
    } else if (pacman.pos.y >= HEIGHT) {
        pacman.pos.y = 0;
    }
}

void moveGhosts() {
    for (int i = 0; i < 4; i++) {
        switch (ghosts[i].dir) {
            case UP:
                ghosts[i].pos.y--;
                break;
            case DOWN:
                ghosts[i].pos.y++;
                break;
            case LEFT:
                ghosts[i].pos.x--;
                break;
            case RIGHT:
                ghosts[i].pos.x++;
                break;
        }

        if (ghosts[i].pos.x < 0) {
            ghosts[i].pos.x = WIDTH - 1;
        } else if (ghosts[i].pos.x >= WIDTH) {
            ghosts[i].pos.x = 0;
        }

        if (ghosts[i].pos.y < 0) {
            ghosts[i].pos.y = HEIGHT - 1;
        } else if (ghosts[i].pos.y >= HEIGHT) {
            ghosts[i].pos.y = 0;
        }
    }
}

void updateGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = ' ';
        }
    }

    grid[pacman.pos.x][pacman.pos.y] = 'P';

    for (int i = 0; i < 4; i++) {
        grid[ghosts[i].pos.x][ghosts[i].pos.y] = 'G';
    }
}

int main() {
    srand(time(NULL));

    initGrid();
    initPacMan();
    initGhosts();

    while (1) {
        updateGrid();
        printGrid();

        movePacMan();
        moveGhosts();

        sleep(1);
    }

    return 0;
}