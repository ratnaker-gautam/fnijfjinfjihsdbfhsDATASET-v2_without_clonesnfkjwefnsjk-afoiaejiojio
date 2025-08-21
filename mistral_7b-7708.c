//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    bool site[WIDTH][HEIGHT];
    int open_sites;
} Board;

void print_board(const Board *board) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j)
            printf(board->site[j][i] ? " . " : " X ");
        printf("\n");
    }
}

bool is_valid_move(int x, int y, const Board *board) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && !board->site[x][y];
}

bool try_spread(int x, int y, Board *board) {
    if (!is_valid_move(x, y, board))
        return false;

    board->site[x][y] = true;
    board->open_sites--;

    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0)
                continue;
            if (try_spread(x + dx, y + dy, board))
                board->site[x][y] = false;
        }
    }

    return true;
}

void simulate_percolation(Board *board) {
    int open_sites = board->open_sites;
    while (open_sites > 0) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (!is_valid_move(x, y, board));

        try_spread(x, y, board);
        open_sites = board->open_sites;
    }
}

int main() {
    srand(time(NULL));
    Board board = { .open_sites = WIDTH * HEIGHT };

    printf("Initial state:\n");
    print_board(&board);

    simulate_percolation(&board);

    printf("Final state:\n");
    print_board(&board);

    return 0;
}