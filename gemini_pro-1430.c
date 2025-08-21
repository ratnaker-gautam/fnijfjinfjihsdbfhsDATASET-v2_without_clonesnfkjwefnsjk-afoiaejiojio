//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int level = 1;
int score = 0;
int lives = 3;

char grid[HEIGHT][WIDTH];

struct Invader {
    int x;
    int y;
    int direction;
};

struct Invader invaders[50];

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
}

void draw_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void init_invaders() {
    for (int i = 0; i < 50; i++) {
        invaders[i].x = rand() % WIDTH;
        invaders[i].y = rand() % HEIGHT;
        invaders[i].direction = 1;
    }
}

void draw_invaders() {
    for (int i = 0; i < 50; i++) {
        grid[invaders[i].y][invaders[i].x] = 'X';
    }
}

void move_invaders() {
    for (int i = 0; i < 50; i++) {
        if (invaders[i].direction == 1) {
            invaders[i].x++;
            if (invaders[i].x == WIDTH) {
                invaders[i].direction = -1;
            }
        } else {
            invaders[i].x--;
            if (invaders[i].x == 0) {
                invaders[i].direction = 1;
            }
        }
    }
}

void check_collisions() {
    for (int i = 0; i < 50; i++) {
        if (grid[invaders[i].y][invaders[i].x] == 'O') {
            score += 100;
            invaders[i].x = rand() % WIDTH;
            invaders[i].y = rand() % HEIGHT;
            invaders[i].direction = 1;
        }
    }
}

int main() {
    srand(time(NULL));

    init_grid();
    init_invaders();

    while (lives > 0) {
        draw_grid();
        move_invaders();
        check_collisions();

        printf("Score: %d\n", score);
        printf("Lives: %d\n", lives);

        sleep(1);
    }

    printf("Game Over!\n");
    printf("Score: %d\n", score);

    return 0;
}