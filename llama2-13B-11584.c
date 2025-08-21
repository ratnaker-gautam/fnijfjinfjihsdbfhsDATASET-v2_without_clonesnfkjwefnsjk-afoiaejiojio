//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25

typedef struct {
    int x;
    int y;
} position_t;

typedef struct {
    position_t start;
    position_t end;
} maze_t;

static position_t player = {0, 0};
static maze_t maze = {
    .start = {1, 1},
    .end = {WINDOW_WIDTH - 2, WINDOW_HEIGHT - 2}
};

static char grid[WINDOW_WIDTH][WINDOW_HEIGHT];

void init_maze() {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            grid[i][j] = ' ';
        }
    }

    for (i = 0; i < WINDOW_WIDTH; i++) {
        grid[i][rand() % WINDOW_HEIGHT] = 'X';
    }
}

void move_player() {
    int direction = getch();

    switch (direction) {
        case 'A':
            player.x -= 2;
            break;
        case 'B':
            player.x += 2;
            break;
        case 'L':
            player.y -= 2;
            break;
        case 'R':
            player.y += 2;
            break;
    }
}

void draw_maze() {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("You are here: %d, %d\n", player.x, player.y);
}

int main() {
    init_maze();

    while (1) {
        draw_maze();
        move_player();

        if (player.x == maze.end.x && player.y == maze.end.y) {
            printf("You won! Congratulations!\n");
            break;
        }
    }

    return 0;
}