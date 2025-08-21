//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define WIDTH 28
#define HEIGHT 31
#define FOOD_COUNT 244

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point position;
    int direction;
    int score;
    int lives;
} Pacman;

typedef struct {
    Point position;
    int direction;
} Ghost;

char map[HEIGHT][WIDTH + 1] = {
    "########################################",
    "#..............#.................#....#",
    "#.####.######.####.###.######.####.#....#",
    "#.#..#.#.......#.#..#.#.#.......#.#..#.#.#",
    "#.#..#.###.###.#.#..#.#.###.###.#.#..#.#.",
    "#.#..#.#.....#.#.#..#.#.#.....#.#.#..#.#.",
    "#.####.###.###.#.####.#.###.###.#.####.#.",
    "#.#..#.#.....#.#.#..#.#.#.....#.#.#..#.#.",
    "#.#..#.###.###.#.#..#.#.###.###.#.#..#.#.",
    "#.#..#..........#.#..#.........#.#..#.#.",
    "#.####.######.####.###.######.####.#....#",
    "#................#.................#....#",
    "########################################"
};

Pacman pacman = {
    .position = { .x = 14, .y = 23 },
    .direction = 0,
    .score = 0,
    .lives = 3
};

Ghost ghosts[4] = {
    { .position = { .x = 12, .y = 14 }, .direction = 0 },
    { .position = { .x = 14, .y = 14 }, .direction = 1 },
    { .position = { .x = 16, .y = 14 }, .direction = 2 },
    { .position = { .x = 14, .y = 16 }, .direction = 3 }
};

int food_count = FOOD_COUNT;

void draw_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (pacman.position.x == x && pacman.position.y == y) {
                printf("O");
            } else if (map[y][x] == '#') {
                printf("#");
            } else if (map[y][x] == '.') {
                printf(".");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_pacman(int direction) {
    if (direction == 0) {
        pacman.position.y--;
    } else if (direction == 1) {
        pacman.position.x++;
    } else if (direction == 2) {
        pacman.position.y++;
    } else if (direction == 3) {
        pacman.position.x--;
    }

    if (map[pacman.position.y][pacman.position.x] == '.') {
        pacman.score++;
        food_count--;
        map[pacman.position.y][pacman.position.x] = ' ';
    }
}

void move_ghosts() {
    for (int i = 0; i < 4; i++) {
        Ghost ghost = ghosts[i];

        int direction = ghost.direction;
        if (rand() % 10 == 0) {
            direction = rand() % 4;
        }

        if (direction == 0) {
            ghost.position.y--;
        } else if (direction == 1) {
            ghost.position.x++;
        } else if (direction == 2) {
            ghost.position.y++;
        } else if (direction == 3) {
            ghost.position.x--;
        }

        if (map[ghost.position.y][ghost.position.x] == '#') {
            ghost.direction = (ghost.direction + 1) % 4;
        }

        ghosts[i] = ghost;

        if (ghost.position.x == pacman.position.x && ghost.position.y == pacman.position.y) {
            pacman.lives--;
            pacman.position = (Point) { .x = 14, .y = 23 };
        }
    }
}

int main() {
    while (pacman.lives > 0 && food_count > 0) {
        draw_map();

        printf("\nScore: %d\nLives: %d\n", pacman.score, pacman.lives);

        char c = getchar();
        if (c == 'w') {
            move_pacman(0);
        } else if (c == 'd') {
            move_pacman(1);
        } else if (c == 's') {
            move_pacman(2);
        } else if (c == 'a') {
            move_pacman(3);
        } else if (c == 'q') {
            break;
        }

        move_ghosts();
    }

    if (pacman.lives == 0) {
        printf("Game Over!\n");
    } else {
        printf("You win!\n");
    }

    return 0;
}