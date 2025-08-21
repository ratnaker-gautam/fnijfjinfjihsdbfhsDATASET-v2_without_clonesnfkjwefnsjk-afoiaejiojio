//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 20)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cell[WINDOW_WIDTH][WINDOW_HEIGHT];
} GameBoard;

void init_game_board(GameBoard *board);
void update_game_board(GameBoard *board);
void draw_game_board(GameBoard *board);

int main() {
    srand(time(NULL));

    GameBoard board;
    init_game_board(&board);

    for (int i = 0; i < 100; i++) {
        update_game_board(&board);
        draw_game_board(&board);
    }

    return 0;
}

void init_game_board(GameBoard *board) {
    for (int i = 0; i < WINDOW_WIDTH; i++) {
        for (int j = 0; j < WINDOW_HEIGHT; j++) {
            board->cell[i][j].x = i % 2 == 0 ? 10 : 0;
            board->cell[i][j].y = j % 2 == 0 ? 10 : 0;
        }
    }
}

void update_game_board(GameBoard *board) {
    for (int i = 0; i < WINDOW_WIDTH; i++) {
        for (int j = 0; j < WINDOW_HEIGHT; j++) {
            if (board->cell[i][j].x == 10) {
                if (board->cell[i][j].y == 10) {
                    // If the cell is alive and has two alive neighbors, keep it alive
                    if (board->cell[i][j].x == 10 && board->cell[i][j].y == 10) {
                        board->cell[i][j].x = 10;
                    } else {
                        // If the cell is alive and has fewer than two alive neighbors, die
                        board->cell[i][j].x = 0;
                    }
                } else {
                    // If the cell is alive and has only one alive neighbor, die
                    board->cell[i][j].x = 0;
                }
            } else {
                // If the cell is dead and has three alive neighbors, come to life
                if (board->cell[i][j].x == 0 && board->cell[i][j].y == 10) {
                    board->cell[i][j].x = 10;
                }
            }
        }
    }
}

void draw_game_board(GameBoard *board) {
    for (int i = 0; i < WINDOW_WIDTH; i++) {
        for (int j = 0; j < WINDOW_HEIGHT; j++) {
            if (board->cell[i][j].x == 10) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}