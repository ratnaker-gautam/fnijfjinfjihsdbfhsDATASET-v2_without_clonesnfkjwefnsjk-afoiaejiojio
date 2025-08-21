//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define CELL_SIZE 10
#define DELAY 100

typedef struct {
    int alive;
    int x;
    int y;
} Cell;

void init_board(Cell board[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j].alive = 0;
        }
    }
}

void draw_board(Cell board[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (board[i][j].alive) {
                printf("  *  ");
            } else {
                printf("  .  ");
            }
        }
        printf("\n");
    }
}

void update_board(Cell board[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < WIDTH && j + l >= 0 && j + l < HEIGHT) {
                        alive_neighbors += board[i + k][j + l].alive;
                    }
                }
            }
            if (board[i][j].alive && (alive_neighbors < 2 || alive_neighbors > 3)) {
                board[i][j].alive = 0;
            } else if (!board[i][j].alive && alive_neighbors == 3) {
                board[i][j].alive = 1;
            }
        }
    }
}

void randomize_board(Cell board[WIDTH][HEIGHT]) {
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j].alive = rand() % 2;
        }
    }
}

void run_game_of_life(Cell board[WIDTH][HEIGHT]) {
    init_board(board);
    randomize_board(board);
    while (1) {
        draw_board(board);
        update_board(board);
        printf("\n");
        sleep(DELAY);
    }
}

int main() {
    Cell board[WIDTH][HEIGHT];
    run_game_of_life(board);
    return 0;
}