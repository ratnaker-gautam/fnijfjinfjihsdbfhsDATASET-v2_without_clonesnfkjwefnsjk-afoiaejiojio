//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 31
#define WALL '#'
#define FOOD '.'
#define PAC_MAN '@'
#define GHOST 'G'

char map[HEIGHT][WIDTH];
int x, y, score;
int ghosts[4][2];

void init() {
    memset(map, WALL, sizeof(map));
    for (int i = 0; i < WIDTH; i++) {
        map[0][i] = map[HEIGHT - 1][i] = WALL;
    }
    for (int i = 1; i < HEIGHT - 1; i++) {
        map[i][0] = map[i][WIDTH - 1] = WALL;
    }
    for (int i = 1; i < HEIGHT - 1; i++) {
        for (int j = 1; j < WIDTH - 1; j++) {
            if (rand() % 10 == 0) {
                map[i][j] = FOOD;
            }
        }
    }
    x = WIDTH / 2;
    y = HEIGHT / 2;
    score = 0;
    for (int i = 0; i < 4; i++) {
        ghosts[i][0] = rand() % WIDTH;
        ghosts[i][1] = rand() % HEIGHT;
    }
}

void print_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x) {
                printf("%c", PAC_MAN);
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int move(int dx, int dy) {
    if (map[y + dy][x + dx] == WALL) {
        return 0;
    }
    if (map[y + dy][x + dx] == FOOD) {
        score++;
    }
    x += dx;
    y += dy;
    return 1;
}

int main() {
    srand(time(NULL));
    init();
    print_map();
    while (1) {
        char c = getchar();
        switch (c) {
            case 'w':
                move(0, -1);
                break;
            case 'a':
                move(-1, 0);
                break;
            case 's':
                move(0, 1);
                break;
            case 'd':
                move(1, 0);
                break;
            case 'q':
                return 0;
        }
        for (int i = 0; i < 4; i++) {
            if (x == ghosts[i][0] && y == ghosts[i][1]) {
                printf("Game Over!\n");
                return 0;
            }
        }
        print_map();
    }
}