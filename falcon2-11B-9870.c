//Falcon2-11B DATASET v1.0 Category: Periodic Table Quiz ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ELEMENTS 9
#define NUM_PLAYERS 2

int board[NUM_ELEMENTS][NUM_ELEMENTS];
int player1_choice[NUM_ELEMENTS];
int player2_choice[NUM_ELEMENTS];

void print_board(int board[NUM_ELEMENTS][NUM_ELEMENTS]) {
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        for (int j = 0; j < NUM_ELEMENTS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void player1(int board[NUM_ELEMENTS][NUM_ELEMENTS]) {
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        for (int j = 0; j < NUM_ELEMENTS; j++) {
            if (board[i][j] == 0) {
                printf("Player 1: Choose an element from the periodic table: ");
                scanf("%d", &player1_choice[i]);
                board[i][j] = player1_choice[i];
                printf("Player 1 chose %d at (%d, %d)\n", player1_choice[i], i, j);
                break;
            }
        }
    }
}

void player2(int board[NUM_ELEMENTS][NUM_ELEMENTS]) {
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        for (int j = 0; j < NUM_ELEMENTS; j++) {
            if (board[i][j] == 0) {
                printf("Player 2: Choose an element from the periodic table: ");
                scanf("%d", &player2_choice[i]);
                board[i][j] = player2_choice[i];
                printf("Player 2 chose %d at (%d, %d)\n", player2_choice[i], i, j);
                break;
            }
        }
    }
}

void game_loop(int board[NUM_ELEMENTS][NUM_ELEMENTS]) {
    int win = 0;
    int tie = 0;
    while (win == 0 && tie == 0) {
        print_board(board);
        player1(board);
        player2(board);
        if (board[0][0] == board[0][1] && board[0][0] == board[0][2] && board[0][0]!= 0) {
            printf("Player 1 wins!\n");
            win = 1;
        } else if (board[1][0] == board[1][1] && board[1][0] == board[1][2] && board[1][0]!= 0) {
            printf("Player 2 wins!\n");
            win = 1;
        } else if (board[0][0] == board[1][0] && board[0][0] == board[2][0] && board[0][0]!= 0) {
            printf("Player 1 wins!\n");
            win = 1;
        } else if (board[0][1] == board[1][1] && board[0][1] == board[2][1] && board[0][1]!= 0) {
            printf("Player 1 wins!\n");
            win = 1;
        } else if (board[0][2] == board[1][2] && board[0][2] == board[2][2] && board[0][2]!= 0) {
            printf("Player 1 wins!\n");
            win = 1;
        } else if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0]!= 0) {
            printf("Player 2 wins!\n");
            win = 1;
        } else if (board[0][2] == board[1][1] && board[0][2] == board[2][0] && board[0][2]!= 0) {
            printf("Player 2 wins!\n");
            win = 1;
        } else if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0]!= 0) {
            printf("Player 1 wins!\n");
            win = 1;
        } else if (board[0][0] == board[1][1] && board[0][0] == board[2][0] && board[0][0]!= 0) {
            printf("Player 2 wins!\n");
            win = 1;
        } else if (board[0][1] == board[1][2] && board[0][1] == board[2][0] && board[0][1]!= 0) {
            printf("Player 2 wins!\n");
            win = 1;
        } else if (board[0][2] == board[1][1] && board[0][2] == board[2][2] && board[0][2]!= 0) {
            printf("Player 2 wins!\n");
            win = 1;
        } else if (board[0][0] == board[1][2] && board[0][0] == board[2][1] && board[0][0]!= 0) {
            printf("Player 2 wins!\n");
            win = 1;
        } else if (board[0][2] == board[1][1] && board[0][2] == board[2][0] && board[0][2]!= 0) {
            printf("Player 2 wins!\n");
            win = 1;
        } else {
            printf("It's a tie!\n");
            tie = 1;
        }
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        for (int j = 0; j < NUM_ELEMENTS; j++) {
            board[i][j] = 0;
        }
    }
    print_board(board);
    game_loop(board);
    return 0;
}