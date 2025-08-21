//Falcon-180B DATASET v1.0 Category: Table Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 10

char board[SIZE][SIZE];
bool game_over = false;
int player = 1;
int move_count = 0;
int win_combination[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};

void draw_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 'X') {
                printf("X ");
            } else if (board[i][j] == 'O') {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void init_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = '_';
        }
    }
}

int check_win() {
    int i;
    for (i = 0; i < 8; i++) {
        int x = win_combination[i][0];
        int y = win_combination[i][1];
        int z = win_combination[i][2];
        if (board[x][y] == board[x][z] && board[x][y]!= '_' && board[y][z] == board[x][y]) {
            return 1;
        } else if (board[y][x] == board[y][z] && board[y][x]!= '_' && board[x][z] == board[y][x]) {
            return 1;
        }
    }
    return 0;
}

int check_draw() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == '_') {
                return 0;
            }
        }
    }
    return 1;
}

void change_player() {
    if (player == 1) {
        player = 2;
    } else {
        player = 1;
    }
}

int main() {
    srand(time(NULL));
    init_board();
    while (!game_over) {
        int x, y;
        draw_board();
        printf("\nPlayer %d's turn.\n", player);
        scanf("%d %d", &x, &y);
        if (board[x - 1][y - 1] == '_') {
            board[x - 1][y - 1] = (player == 1)? 'X' : 'O';
            move_count++;
            if (check_win()) {
                printf("\nPlayer %d wins!\n", player);
                game_over = true;
            } else if (check_draw()) {
                printf("\nIt's a draw.\n");
                game_over = true;
            } else {
                change_player();
            }
        } else {
            printf("Invalid move.\n");
        }
    }
    return 0;
}