//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define BOARD_SIZE 10
#define NUM_TRIALS 100

typedef struct {
    int grid[BOARD_SIZE][BOARD_SIZE];
    int width, height;
} Board;

void print_board(const Board *board) {
    for (int i = 0; i < board->height; ++i) {
        for (int j = 0; j < board->width; ++j)
            printf(board->grid[i][j] ? "##" : " .");
        printf("\n");
    }
}

bool is_valid_position(const Board *board, int x, int y) {
    return x >= 0 && x < board->width && y >= 0 && y < board->height;
}

bool fill_randomly(Board *board, int num_occupied) {
    int occupied = 0;
    bool filled = false;

    while (occupied < num_occupied) {
        int x, y;

        do {
            x = rand() % board->width;
            y = rand() % board->height;
        } while (!is_valid_position(board, x, y) || board->grid[y][x]);

        board->grid[y][x] = 1;
        occupied++;
    }

    filled = true;

    return filled;
}

bool percolate(Board *board, int x, int y) {
    if (!is_valid_position(board, x, y))
        return false;

    if (board->grid[y][x]) {
        board->grid[y][x] = 0;
        for (int i = y - 1; i >= 0; --i) {
            if (board->grid[i][x]) {
                board->grid[i][x] = 0;
                if (i == 0)
                    return true;
                else
                    if (percolate(board, x, i))
                        return true;
            }
        }
    }

    return false;
}

bool simulate(Board *board, int num_occupied) {
    clock_t start = clock();

    if (!fill_randomly(board, num_occupied))
        return false;

    bool percolated = percolate(board, rand() % board->width, rand() % board->height);

    clock_t end = clock();
    double time_taken = (end - start) / (double)CLOCKS_PER_SEC;

    printf("Trial completed in %.2f seconds\n", time_taken);
    print_board(board);

    return percolated;
}

int main(void) {
    srand(time(NULL));

    Board board = { .width = BOARD_SIZE, .height = BOARD_SIZE };

    for (int i = 0; i < NUM_TRIALS; ++i) {
        int num_occupied = rand() % (BOARD_SIZE * BOARD_SIZE / 2) + BOARD_SIZE / 2;
        simulate(&board, num_occupied);
    }

    return EXIT_SUCCESS;
}