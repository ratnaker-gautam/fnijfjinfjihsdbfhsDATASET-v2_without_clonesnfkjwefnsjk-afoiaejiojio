//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define BOARD_SIZE 10
#define BOARD_HEIGHT 10

void generate_board(char board[BOARD_SIZE][BOARD_HEIGHT], int player_count) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_HEIGHT; j++) {
            board[i][j] = '.';
        }
    }

    for (i = 0; i < player_count; i++) {
        int x, y;
        do {
            x = rand() % BOARD_SIZE;
            y = rand() % BOARD_HEIGHT;
        } while (board[x][y]!= '.');

        board[x][y] = 'X';
    }
}

void print_board(char board[BOARD_SIZE][BOARD_HEIGHT]) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_HEIGHT; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char board[BOARD_SIZE][BOARD_HEIGHT];
    generate_board(board, MAX_PLAYERS);

    int player_count = 0;
    char player_name[MAX_PLAYERS][20];
    char *name;

    while (player_count < MAX_PLAYERS) {
        printf("Enter your name: ");
        scanf("%s", name);
        strcpy(player_name[player_count], name);
        player_count++;
    }

    int turn = 0;
    while (turn < MAX_PLAYERS) {
        printf("Player %s's turn\n", player_name[turn % MAX_PLAYERS]);
        print_board(board);

        char move[3];
        scanf("%s", move);

        int x, y;
        sscanf(move, "%d,%d", &x, &y);

        if (board[x][y] == '.') {
            board[x][y] = 'O';
            turn++;
        } else {
            printf("Invalid move\n");
        }
    }

    printf("Game over\n");

    return 0;
}