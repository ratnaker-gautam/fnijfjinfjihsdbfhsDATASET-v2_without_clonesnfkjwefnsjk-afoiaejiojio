//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MINES 10
#define EMPTY '.'
#define MINE '*'
#define REVEAL 'R'
#define FLAG 'F'

char board[ROWS][COLS];
int mines_left;
int moves;

void generate_board(void)
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = EMPTY;
        }
    }

    int mine_count = 0;
    while (mine_count < MINES) {
        int x, y;
        do {
            x = rand() % ROWS;
            y = rand() % COLS;
        } while (board[x][y] == MINE);

        board[x][y] = MINE;
        mine_count++;
    }
}

void print_board(void)
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void reveal_cell(int x, int y)
{
    if (board[x][y] == EMPTY) {
        board[x][y] = REVEAL;
        if (x > 0 && board[x - 1][y] == MINE) {
            board[x - 1][y] = FLAG;
        }
        if (x < ROWS - 1 && board[x + 1][y] == MINE) {
            board[x + 1][y] = FLAG;
        }
        if (y > 0 && board[x][y - 1] == MINE) {
            board[x][y - 1] = FLAG;
        }
        if (y < COLS - 1 && board[x][y + 1] == MINE) {
            board[x][y + 1] = FLAG;
        }
    } else if (board[x][y] == MINE) {
        printf("You hit a mine! Game over.\n");
        exit(0);
    } else if (board[x][y] == FLAG) {
        printf("You already revealed this cell.\n");
    }
}

int main(void)
{
    srand(time(NULL));
    generate_board();
    print_board();

    int x, y;
    while (1) {
        printf("Enter your move (row, column): ");
        scanf("%d %d", &x, &y);

        if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
            printf("Invalid move.\n");
            continue;
        }

        if (board[x][y] == EMPTY) {
            reveal_cell(x, y);
            moves++;
        } else if (board[x][y] == MINE) {
            printf("You hit a mine! Game over.\n");
            exit(0);
        } else if (board[x][y] == FLAG) {
            printf("You already revealed this cell.\n");
        }
    }

    return 0;
}