//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 21
#define HEIGHT 21
#define SAND_GRAIN 0
#define EMPTY_CELL 1
#define FULL_CELL 2

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    int grid[HEIGHT][WIDTH];
    int num_sites;
    int num_full_cells;
} board;

void print_board(board b) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1)
                printf("***");
            else if (b.grid[i][j] == SAND_GRAIN)
                printf("~");
            else if (b.grid[i][j] == FULL_CELL)
                printf("##");
            else
                printf(".");
        }
        printf("\n");
    }
}

bool is_valid_move(point p, board b) {
    return (p.x >= 0 && p.x < WIDTH && p.y >= 0 && p.y < HEIGHT && b.grid[p.y][p.x] == SAND_GRAIN);
}

void add_grain(point p, board *b) {
    if (is_valid_move(p, *b)) {
        b->grid[p.y][p.x] = FULL_CELL;
        b->num_full_cells++;
    }
}

point random_point(board b) {
    point p;
    do {
        p.x = rand() % WIDTH;
        p.y = rand() % HEIGHT;
    } while (b.grid[p.y][p.x] != SAND_GRAIN);
    return p;
}

void fill_board_with_sand(board *b) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            b->grid[i][j] = SAND_GRAIN;
        }
    }
    b->num_sites = WIDTH * HEIGHT;
}

void percolation_experiment(board *b, int num_experiments) {
    int i;
    for (i = 0; i < num_experiments; i++) {
        fill_board_with_sand(b);
        point current_point;
        while (b->num_full_cells < (WIDTH * HEIGHT) / 2) {
            current_point = random_point(*b);
            add_grain(current_point, b);
        }
        printf("Experiment %d completed. Number of full cells: %d\n", i + 1, b->num_full_cells);
        print_board(*b);
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    board b;
    int num_experiments = 5;
    percolation_experiment(&b, num_experiments);
    return 0;
}