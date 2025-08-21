//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31

enum direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct point {
    int x;
    int y;
};

struct pacman {
    struct point pos;
    enum direction dir;
    int score;
};

struct ghost {
    struct point pos;
    enum direction dir;
    int speed;
};

struct maze {
    char grid[HEIGHT][WIDTH];
    struct point start;
};

void init_maze(struct maze *maze) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                maze->grid[i][j] = '#';
            } else {
                maze->grid[i][j] = ' ';
            }
        }
    }

    maze->start.x = 14;
    maze->start.y = 15;
}

void print_maze(struct maze *maze, struct pacman *pacman, struct ghost *ghost) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman->pos.y && j == pacman->pos.x) {
                printf("P");
            } else if (i == ghost->pos.y && j == ghost->pos.x) {
                printf("G");
            } else {
                printf("%c", maze->grid[i][j]);
            }
        }
        printf("\n");
    }
}

void move_pacman(struct pacman *pacman, struct maze *maze) {
    switch (pacman->dir) {
        case UP:
            if (maze->grid[pacman->pos.y - 1][pacman->pos.x] != '#') {
                pacman->pos.y--;
            }
            break;
        case DOWN:
            if (maze->grid[pacman->pos.y + 1][pacman->pos.x] != '#') {
                pacman->pos.y++;
            }
            break;
        case LEFT:
            if (maze->grid[pacman->pos.y][pacman->pos.x - 1] != '#') {
                pacman->pos.x--;
            }
            break;
        case RIGHT:
            if (maze->grid[pacman->pos.y][pacman->pos.x + 1] != '#') {
                pacman->pos.x++;
            }
            break;
    }
}

void move_ghost(struct ghost *ghost, struct pacman *pacman, struct maze *maze) {
    int dx = pacman->pos.x - ghost->pos.x;
    int dy = pacman->pos.y - ghost->pos.y;

    if (abs(dx) > abs(dy)) {
        if (dx > 0) {
            if (maze->grid[ghost->pos.y][ghost->pos.x + 1] != '#') {
                ghost->pos.x++;
            }
        } else {
            if (maze->grid[ghost->pos.y][ghost->pos.x - 1] != '#') {
                ghost->pos.x--;
            }
        }
    } else {
        if (dy > 0) {
            if (maze->grid[ghost->pos.y + 1][ghost->pos.x] != '#') {
                ghost->pos.y++;
            }
        } else {
            if (maze->grid[ghost->pos.y - 1][ghost->pos.x] != '#') {
                ghost->pos.y--;
            }
        }
    }
}

int main() {
    struct maze maze;
    struct pacman pacman;
    struct ghost ghost;

    init_maze(&maze);

    pacman.pos = maze.start;
    pacman.dir = RIGHT;
    pacman.score = 0;

    ghost.pos.x = 10;
    ghost.pos.y = 10;
    ghost.dir = RIGHT;
    ghost.speed = 1;

    while (1) {
        print_maze(&maze, &pacman, &ghost);

        // Get user input
        char input = getchar();

        // Move Pac-Man
        switch (input) {
            case 'w':
                pacman.dir = UP;
                break;
            case 's':
                pacman.dir = DOWN;
                break;
            case 'a':
                pacman.dir = LEFT;
                break;
            case 'd':
                pacman.dir = RIGHT;
                break;
        }

        move_pacman(&pacman, &maze);

        // Move ghost
        move_ghost(&ghost, &pacman, &maze);

        // Check for collision
        if (pacman.pos.x == ghost.pos.x && pacman.pos.y == ghost.pos.y) {
            printf("Game over!\n");
            break;
        }

        // Check for win
        int count = 0;
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (maze.grid[i][j] == ' ') {
                    count++;
                }
            }
        }

        if (count == 0) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}