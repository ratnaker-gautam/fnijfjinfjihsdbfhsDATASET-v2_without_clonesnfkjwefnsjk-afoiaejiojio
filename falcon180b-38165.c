//Falcon-180B DATASET v1.0 Category: Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_MINES 50

struct Cell {
    int row;
    int col;
    int is_mine;
    int num_adjacent_mines;
};

void generate_board(struct Cell board[MAX_ROWS][MAX_COLS]) {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i][j].is_mine = 0;
            board[i][j].num_adjacent_mines = 0;
        }
    }

    for (i = 0; i < MAX_MINES; i++) {
        int x, y;
        do {
            x = rand() % MAX_ROWS;
            y = rand() % MAX_COLS;
        } while (board[x][y].is_mine);

        board[x][y].is_mine = 1;
    }
}

void print_board(struct Cell board[MAX_ROWS][MAX_COLS]) {
    int i, j;

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (board[i][j].is_mine) {
                printf("*");
            } else {
                printf("%d", board[i][j].num_adjacent_mines);
            }
        }
        printf("\n");
    }
}

int main() {
    struct Cell board[MAX_ROWS][MAX_COLS];

    generate_board(board);
    print_board(board);

    return 0;
}