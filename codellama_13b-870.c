//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Linus Torvalds
#include <stdio.h>
    #include <stdlib.h>

    #define ROWS 5
    #define COLS 5

    typedef struct {
        int x, y;
    } cell_t;

    typedef struct {
        int alive;
        cell_t position;
    } game_of_life_t;

    game_of_life_t board[ROWS][COLS];

    void print_board() {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (board[i][j].alive) {
                    printf("X");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }

    void update_board() {
        int alive_neighbors;
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                alive_neighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (k == 0 && l == 0) continue;
                        if (board[i + k][j + l].alive) {
                            alive_neighbors++;
                        }
                    }
                }
                if (alive_neighbors == 2 || alive_neighbors == 3) {
                    board[i][j].alive = 1;
                } else {
                    board[i][j].alive = 0;
                }
            }
        }
    }

    int main() {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                board[i][j].alive = 0;
                board[i][j].position.x = i;
                board[i][j].position.y = j;
            }
        }

        board[2][3].alive = 1;
        board[2][4].alive = 1;
        board[3][2].alive = 1;
        board[3][3].alive = 1;
        board[3][4].alive = 1;

        print_board();

        for (int i = 0; i < 10; i++) {
            update_board();
            print_board();
        }

        return 0;
    }