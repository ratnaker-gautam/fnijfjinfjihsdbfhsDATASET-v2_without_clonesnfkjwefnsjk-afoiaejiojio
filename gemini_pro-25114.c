//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

#define ALIVE '*'
#define DEAD ' '

typedef struct {
    char grid[HEIGHT][WIDTH];
    int generation;
} Game;

Game game;

void init_game() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            game.grid[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
    game.generation = 0;
}

void print_game() {
    printf("Generation %d\n", game.generation);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", game.grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbours(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            if (x + i < 0 || x + i >= HEIGHT || y + j < 0 || y + j >= WIDTH) continue;
            if (game.grid[x + i][y + j] == ALIVE) count++;
        }
    }
    return count;
}

void update_game() {
    char new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbours = count_neighbours(i, j);
            if (game.grid[i][j] == ALIVE) {
                if (neighbours < 2 || neighbours > 3) new_grid[i][j] = DEAD;
                else new_grid[i][j] = ALIVE;
            } else {
                if (neighbours == 3) new_grid[i][j] = ALIVE;
                else new_grid[i][j] = DEAD;
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            game.grid[i][j] = new_grid[i][j];
        }
    }
    game.generation++;
}

int main() {
    srand(time(NULL));
    init_game();
    while (1) {
        print_game();
        update_game();
        getchar();
    }
    return 0;
}