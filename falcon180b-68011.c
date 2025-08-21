//Falcon-180B DATASET v1.0 Category: Checkers Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define MAX_PLAYERS 2
#define EMPTY '.'
#define PLAYER1 'X'
#define PLAYER2 'O'

enum {
    RED = 1,
    BLUE = 2,
    GREEN = 3,
    YELLOW = 4
};

void print_board(char board[BOARD_SIZE][BOARD_SIZE], int player_turn) {
    int i, j;
    for(i = 0; i < BOARD_SIZE; i++) {
        for(j = 0; j < BOARD_SIZE; j++) {
            if(board[i][j] == EMPTY) {
                printf(" %c ", (player_turn == 1)? 'X' : 'O');
            } else {
                printf(" %c ", board[i][j]);
            }
        }
        printf("\n");
    }
}

int is_board_full(char board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;
    for(i = 0; i < BOARD_SIZE; i++) {
        for(j = 0; j < BOARD_SIZE; j++) {
            if(board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

int get_empty_position(char board[BOARD_SIZE][BOARD_SIZE], int player_turn) {
    int i, j;
    for(i = 0; i < BOARD_SIZE; i++) {
        for(j = 0; j < BOARD_SIZE; j++) {
            if(board[i][j] == EMPTY) {
                return (player_turn == 1)? i*BOARD_SIZE+j : (i*BOARD_SIZE+j)+BOARD_SIZE;
            }
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int board[BOARD_SIZE][BOARD_SIZE];
    memset(board, EMPTY, sizeof(board));
    int player_turn = 1;
    int player1_score = 0;
    int player2_score = 0;
    int game_over = 0;

    while(!game_over) {
        int empty_position = get_empty_position(board, player_turn);
        if(empty_position == -1) {
            game_over = 1;
            if(player_turn == 1) {
                printf("Player 1 wins!\n");
            } else {
                printf("Player 2 wins!\n");
            }
            break;
        }
        int x = empty_position / BOARD_SIZE;
        int y = empty_position % BOARD_SIZE;
        board[x][y] = (player_turn == 1)? PLAYER1 : PLAYER2;
        player_turn = (player_turn == 1)? 2 : 1;
        player1_score++;
        player2_score++;
        if(player1_score == 3 || player2_score == 3) {
            game_over = 1;
            printf("Player %d wins!\n", (player1_score == 3)? 1 : 2);
            break;
        }
    }

    return 0;
}