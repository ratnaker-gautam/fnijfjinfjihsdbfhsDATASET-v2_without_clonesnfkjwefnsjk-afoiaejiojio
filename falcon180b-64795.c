//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define NUM_MINES 10

enum {
    EMPTY = 0,
    MINE = -1,
    REVEALED_EMPTY = 1,
    REVEALED_MINE = -2
};

int board[ROWS][COLS];
int num_mines_left;

void init_board() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = EMPTY;
        }
    }
    num_mines_left = NUM_MINES;
    place_mines();
}

void place_mines() {
    int count = 0;
    while (count < num_mines_left) {
        int x, y;
        do {
            x = rand() % ROWS;
            y = rand() % COLS;
        } while (board[x][y] == MINE);
        board[x][y] = MINE;
        count++;
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == MINE) {
                printf("*");
            } else {
                printf("%d", board[i][j]);
            }
            printf(" ");
        }
        printf("\n");
    }
}

int reveal_tile(int x, int y) {
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
        return 0;
    }
    if (board[x][y] == MINE) {
        printf("You hit a mine! Game over.\n");
        return 1;
    } else if (board[x][y] == EMPTY) {
        printf("Revealed an empty tile.\n");
        return 0;
    } else {
        printf("Revealed a tile with value %d.\n", board[x][y]);
        return 0;
    }
}

int main() {
    init_board();
    print_board();
    int x, y;
    while (1) {
        printf("Enter the coordinates of the tile you want to reveal (row col): ");
        scanf("%d %d", &x, &y);
        if (reveal_tile(x, y)) {
            break;
        }
    }
    return 0;
}