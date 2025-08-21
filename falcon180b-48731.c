//Falcon-180B DATASET v1.0 Category: Table Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define BOARD_NUM 9

int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
char player_mark[2] = {'X', 'O'};
int current_player = 0;
int game_over = 0;

void print_board() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int check_winner() {
    int i, j;

    // Check horizontal lines
    for (i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    // Check vertical lines
    for (j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return board[0][j];
        }
    }

    // Check diagonal lines
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    return -1;
}

int main() {
    srand(time(NULL));
    int player_choice;

    do {
        system("clear");
        print_board();

        printf("Player %c's turn\n", player_mark[current_player]);
        player_choice = rand() % BOARD_SIZE * BOARD_SIZE;

        while (board[player_choice / BOARD_SIZE][player_choice % BOARD_SIZE]!= 0) {
            player_choice = rand() % BOARD_SIZE * BOARD_SIZE;
        }

        board[player_choice / BOARD_SIZE][player_choice % BOARD_SIZE] = current_player + 1;

        game_over = check_winner();

        if (game_over!= -1) {
            printf("Player %c wins!\n", player_mark[game_over - 1]);
            break;
        }

        current_player =!current_player;
    } while (1);

    return 0;
}