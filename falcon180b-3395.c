//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ROWS 5
#define COLS 5

char board[ROWS][COLS];
bool game_over = false;

void generate_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = '-';
        }
    }
}

void draw_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void place_ship(int row, int col, char ship_size) {
    int i, j;
    if (ship_size =='s') {
        for (i = row; i < row + 2; i++) {
            for (j = col; j < col + 2; j++) {
                board[i][j] ='s';
            }
        }
    } else if (ship_size =='m') {
        for (i = row; i < row + 3; i++) {
            for (j = col; j < col + 3; j++) {
                board[i][j] ='m';
            }
        }
    } else if (ship_size == 'l') {
        for (i = row; i < row + 4; i++) {
            for (j = col; j < col + 4; j++) {
                board[i][j] = 'l';
            }
        }
    }
}

bool check_hit(int row, int col) {
    if (board[row][col]!= '-') {
        return true;
    } else {
        return false;
    }
}

int main() {
    srand(time(NULL));
    generate_board();
    int player_row, player_col, enemy_row, enemy_col;
    char ship_size;
    bool valid_move = false;

    while (!game_over) {
        draw_board();
        printf("Enter your move (row col): ");
        scanf("%d %d", &player_row, &player_col);
        if (player_row >= 0 && player_row < ROWS && player_col >= 0 && player_col < COLS) {
            if (board[player_row][player_col] == '-') {
                board[player_row][player_col] = 'x';
                valid_move = true;
            } else {
                printf("Invalid move\n");
            }
        } else {
            printf("Invalid move\n");
        }

        if (valid_move) {
            enemy_row = rand() % ROWS;
            enemy_col = rand() % COLS;
            while (board[enemy_row][enemy_col]!= '-') {
                enemy_row = rand() % ROWS;
                enemy_col = rand() % COLS;
            }
            place_ship(enemy_row, enemy_col,'s');
        }

        valid_move = false;
    }

    return 0;
}