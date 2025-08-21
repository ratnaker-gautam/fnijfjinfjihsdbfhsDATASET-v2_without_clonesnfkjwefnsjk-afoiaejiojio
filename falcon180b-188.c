//Falcon-180B DATASET v1.0 Category: Table Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define NUM_MINES 10

int rows, cols, mines;
int board[MAX_ROWS][MAX_COLS];
int mines_left;

void init_board() {
    srand(time(NULL));
    rows = rand() % MAX_ROWS + 1;
    cols = rand() % MAX_COLS + 1;
    mines = NUM_MINES;
    mines_left = mines;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            board[i][j] = -1;
        }
    }

    for (int i = 0; i < mines; i++) {
        int x, y;
        do {
            x = rand() % rows;
            y = rand() % cols;
        } while (board[x][y] == -1);
        board[x][y] = -2;
    }
}

void print_board() {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (board[i][j] == -1) {
                printf("X ");
            } else if (board[i][j] == -2) {
                printf("* ");
            } else {
                printf("%d ", board[i][j]);
            }
        }
        printf("\n");
    }
}

void reveal_cell(int x, int y) {
    if (board[x][y] == -1) {
        printf("You uncovered a mine! Game over.\n");
        exit(1);
    } else if (board[x][y] == -2) {
        printf("You uncovered a blank cell.\n");
    } else {
        printf("You uncovered a cell with a value of %d.\n", board[x][y]);
    }
}

int main() {
    init_board();
    print_board();

    int x, y;
    while (mines_left > 0) {
        printf("Enter row and column to reveal: ");
        scanf("%d %d", &x, &y);
        reveal_cell(x, y);

        if (board[x][y] == -1) {
            printf("You lost the game.\n");
            exit(0);
        } else if (board[x][y] == -2) {
            mines_left--;
        }
    }

    printf("Congratulations! You won the game.\n");
    return 0;
}