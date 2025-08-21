//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 60
#define POPULATION 200

void init_population(int board[HEIGHT][WIDTH]) {
    srand(time(NULL));
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            board[y][x] = rand() % 2;
        }
    }
}

void print_board(int board[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (board[y][x] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation(int board[HEIGHT][WIDTH]) {
    int x, y;
    int new_board[HEIGHT][WIDTH];
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int alive_neighbors = 0;
            if (x > 0 && board[y][x - 1] == 1) {
                alive_neighbors++;
            }
            if (x < WIDTH - 1 && board[y][x + 1] == 1) {
                alive_neighbors++;
            }
            if (y > 0 && board[y - 1][x] == 1) {
                alive_neighbors++;
            }
            if (y < HEIGHT - 1 && board[y + 1][x] == 1) {
                alive_neighbors++;
            }
            if (alive_neighbors == 3 || alive_neighbors == 2 && board[y][x] == 1) {
                new_board[y][x] = 1;
            } else {
                new_board[y][x] = 0;
            }
        }
    }
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            board[y][x] = new_board[y][x];
        }
    }
}

int main() {
    int board[HEIGHT][WIDTH];
    init_population(board);
    int generation = 0;
    while (1) {
        system("clear");
        print_board(board);
        printf("Generation: %d\n", generation);
        next_generation(board);
        generation++;
        usleep(100000);
    }
    return 0;
}