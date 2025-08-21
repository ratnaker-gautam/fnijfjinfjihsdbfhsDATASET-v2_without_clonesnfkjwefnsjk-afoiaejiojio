//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define ALIVE 'O'
#define DEAD '.'
#define DELAY 50000

char world[HEIGHT][WIDTH];
bool running = true;

void init_world() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            world[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

void print_world() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(world[i][j]);
        }
        putchar('\n');
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx < 0 || nx >= HEIGHT || ny < 0 || ny >= WIDTH) {
                continue;
            }
            count += (world[nx][ny] == ALIVE);
        }
    }
    return count;
}

void update_world() {
    char new_world[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (world[i][j] == ALIVE) {
                new_world[i][j] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
            } else {
                new_world[i][j] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    memcpy(world, new_world, sizeof(world));
}

void game_loop() {
    while (running) {
        print_world();
        update_world();
        usleep(DELAY);
    }
}

void handle_input() {
    char c = getchar();
    switch (c) {
        case 'q':
            running = false;
            break;
        case 's':
            print_world();
            break;
        case 'r':
            init_world();
            break;
    }
}

int main() {
    srand(time(NULL));
    init_world();
    game_loop();
    return 0;
}