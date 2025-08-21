//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define CHAR_DEAD '.'
#define CHAR_ALIVE '*'

typedef struct {
    int x;
    int y;
} cell;

bool is_alive(int grid[WIDTH][HEIGHT], int x, int y) {
    return grid[x][y] == CHAR_ALIVE;
}

int count_neighbours(int grid[WIDTH][HEIGHT], int x, int y) {
    int count = 0;

    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i < 0 || i >= WIDTH || j < 0 || j >= HEIGHT) continue;
            if (i == x && j == y) continue;
            count += is_alive(grid, i, j) ? 1 : 0;
        }
    }

    return count;
}

void print_grid(const char char_dead, const char char_alive, int grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", is_alive(grid, j, i) ? char_alive : char_dead);
        }
        printf("\n");
    }
}

void update_grid(int grid[WIDTH][HEIGHT]) {
    int new_grid[WIDTH][HEIGHT];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbours = count_neighbours(grid, j, i);

            if (is_alive(grid, j, i)) {
                new_grid[j][i] = neighbours < 2 || neighbours > 3 ? CHAR_DEAD : CHAR_ALIVE;
            } else {
                new_grid[j][i] = neighbours == 3 ? CHAR_ALIVE : CHAR_DEAD;
            }
        }
    }

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main(void) {
    srand(time(NULL));

    int grid[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = CHAR_DEAD;
            if (rand() % 10 < 5) {
                grid[i][j] = CHAR_ALIVE;
            }
        }
    }

    printf("Initial state:\n");
    print_grid(CHAR_DEAD, CHAR_ALIVE, grid);

    for (int i = 0; i < 5; i++) {
        update_grid(grid);
        printf("Generation %d:\n", i + 1);
        print_grid(CHAR_DEAD, CHAR_ALIVE, grid);
        sleep(1);
    }

    return EXIT_SUCCESS;
}