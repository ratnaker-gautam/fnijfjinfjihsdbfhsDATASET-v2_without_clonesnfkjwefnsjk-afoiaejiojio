//Falcon-180B DATASET v1.0 Category: Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_MINES 20

void init_board(char board[MAX_ROWS][MAX_COLS]) {
    int i, j, count = 0;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i][j] = '*';
        }
    }

    while (count < MAX_MINES) {
        int x, y;
        do {
            x = rand() % MAX_ROWS;
            y = rand() % MAX_COLS;
        } while (board[x][y] == '*');

        board[x][y] = '*';
        count++;
    }
}

void print_board(char board[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char board[MAX_ROWS][MAX_COLS];
    init_board(board);

    int player_row = 0, player_col = 0;
    while (1) {
        system("clear");
        print_board(board);

        char input;
        scanf("%c", &input);

        switch (input) {
        case 'w':
            if (player_row > 0 && board[player_row - 1][player_col]!= '*') {
                player_row--;
            }
            break;
        case's':
            if (player_row < MAX_ROWS - 1 && board[player_row + 1][player_col]!= '*') {
                player_row++;
            }
            break;
        case 'a':
            if (player_col > 0 && board[player_row][player_col - 1]!= '*') {
                player_col--;
            }
            break;
        case 'd':
            if (player_col < MAX_COLS - 1 && board[player_row][player_col + 1]!= '*') {
                player_col++;
            }
            break;
        case 'q':
            exit(0);
        default:
            break;
        }

        if (board[player_row][player_col] == '*') {
            printf("You hit a mine! Game over.\n");
            exit(0);
        }
    }

    return 0;
}