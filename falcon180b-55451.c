//Falcon-180B DATASET v1.0 Category: Game ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define EMPTY '.'
#define PLAYER_A 'X'
#define PLAYER_B 'O'
#define WIN 'W'

char board[ROWS][COLS];
char current_player = PLAYER_A;

void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_win() {
    for (int i = 0; i < ROWS; i++) {
        if (board[i][0]!= EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
        if (board[0][i]!= EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }
    if (board[0][0]!= EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if (board[0][2]!= EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }
    return 0;
}

void switch_player() {
    if (current_player == PLAYER_A) {
        current_player = PLAYER_B;
    } else {
        current_player = PLAYER_A;
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int player_choice;
    while (1) {
        print_board();
        player_choice = rand() % 9;
        while (board[player_choice / 3][player_choice % 3]!= EMPTY) {
            player_choice = rand() % 9;
        }
        if (current_player == PLAYER_A) {
            board[player_choice / 3][player_choice % 3] = PLAYER_A;
        } else {
            board[player_choice / 3][player_choice % 3] = PLAYER_B;
        }
        if (check_win() == 1) {
            printf("Player %c wins!\n", current_player);
            break;
        }
        switch_player();
    }
    return 0;
}