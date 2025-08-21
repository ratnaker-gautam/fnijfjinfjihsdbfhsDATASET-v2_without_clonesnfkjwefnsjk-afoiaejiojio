//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define PLAYER_X 40
#define PLAYER_Y 20

char grid[HEIGHT][WIDTH];
int player_x = 40, player_y = 20;
int score = 0;
int level = 1;
int game_over = 0;

void draw_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player_x && y == player_y) {
                printf("@");
            } else if (grid[y][x] == '#') {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == '#') {
                if (rand() % 100 < 10) {
                    grid[y][x] = ' ';
                }
            } else if (rand() % 100 < 5) {
                grid[y][x] = '#';
            }
        }
    }
}

int tick() {
    draw_grid();

    char c = getchar();
    switch (c) {
        case 'w':
            if (player_y > 0 && grid[player_y - 1][player_x] != '#') {
                player_y--;
            }
            break;
        case 'a':
            if (player_x > 0 && grid[player_y][player_x - 1] != '#') {
                player_x--;
            }
            break;
        case 's':
            if (player_y < HEIGHT - 1 && grid[player_y + 1][player_x] != '#') {
                player_y++;
            }
            break;
        case 'd':
            if (player_x < WIDTH - 1 && grid[player_y][player_x + 1] != '#') {
                player_x++;
            }
            break;
    }

    if (grid[player_y][player_x] == '#') {
        game_over = 1;
    }

    if (score > level * 100) {
        level++;
    }

    return game_over;
}

int main() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = ' ';
        }
    }

    for (int x = 0; x < WIDTH; x++) {
        grid[0][x] = '#';
        grid[HEIGHT - 1][x] = '#';
    }

    for (int y = 0; y < HEIGHT; y++) {
        grid[y][0] = '#';
        grid[y][WIDTH - 1] = '#';
    }

    while (!game_over) {
        tick();
    }

    printf("Game over! Score: %d", score);

    return 0;
}