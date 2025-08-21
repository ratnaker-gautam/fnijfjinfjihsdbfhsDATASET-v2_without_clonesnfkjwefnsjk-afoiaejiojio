//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define NUM_MINES 10

char board[MAX_ROWS][MAX_COLS];
int num_rows, num_cols;
int num_mines_remaining;

void init_board() {
    srand(time(NULL));
    num_rows = rand() % (MAX_ROWS - 2) + 3;
    num_cols = rand() % (MAX_COLS - 2) + 3;
    num_mines_remaining = NUM_MINES;
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            board[i][j] = '.';
        }
    }
    place_mines();
}

void place_mines() {
    int count = 0;
    while (count < num_mines_remaining) {
        int x, y;
        do {
            x = rand() % num_rows;
            y = rand() % num_cols;
        } while (board[x][y] == '*');
        board[x][y] = '*';
        count++;
    }
}

int check_win() {
    int count = 0;
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            if (board[i][j] == '*') {
                count++;
            }
        }
    }
    return count == num_mines_remaining;
}

int main() {
    init_board();
    int player_x = 0, player_y = 0;
    while (1) {
        system("clear");
        for (int i = 0; i < num_rows; i++) {
            for (int j = 0; j < num_cols; j++) {
                if (i == player_x && j == player_y) {
                    printf("@");
                } else if (board[i][j] == '*') {
                    printf("*");
                } else {
                    printf(". ");
                }
            }
            printf("\n");
        }
        if (check_win()) {
            printf("You win!\n");
            break;
        }
        char move;
        scanf("%c", &move);
        switch (move) {
            case 'w':
                if (player_y > 0 && board[player_x][player_y - 1]!= '*') {
                    player_y--;
                }
                break;
            case's':
                if (player_y < num_cols - 1 && board[player_x][player_y + 1]!= '*') {
                    player_y++;
                }
                break;
            case 'a':
                if (player_x > 0 && board[player_x - 1][player_y]!= '*') {
                    player_x--;
                }
                break;
            case 'd':
                if (player_x < num_rows - 1 && board[player_x + 1][player_y]!= '*') {
                    player_x++;
                }
                break;
            default:
                printf("Invalid move.\n");
        }
        if (board[player_x][player_y] == '*') {
            printf("You hit a mine! Game over.\n");
            break;
        }
    }
    return 0;
}