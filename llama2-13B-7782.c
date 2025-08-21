//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TABLE_SIZE 10
#define PLAYER_COUNT 4

// Structure to store player information
typedef struct {
    char name[50];
    int score;
} player_t;

// Function to initialize the game
void init_game(player_t players[PLAYER_COUNT]) {
    int i;
    for (i = 0; i < PLAYER_COUNT; i++) {
        players[i].score = 0;
        strcpy(players[i].name, "Player ");
        players[i].name[strlen(players[i].name) - 1] = i + '1';
    }
}

// Function to print the game board
void print_board(player_t board[TABLE_SIZE][PLAYER_COUNT]) {
    int i, j;
    for (i = 0; i < TABLE_SIZE; i++) {
        for (j = 0; j < PLAYER_COUNT; j++) {
            printf("%c", board[i][j].name[0]);
        }
        printf("\n");
    }
}

// Function to make a move
void make_move(player_t board[TABLE_SIZE][PLAYER_COUNT], int row, int col) {
    int i, j;
    for (i = 0; i < PLAYER_COUNT; i++) {
        if (board[row][i].score == 0) {
            board[row][i].score = 1;
            board[row][col].score = -1;
            break;
        }
    }
}

// Function to check for a win
int check_win(player_t board[TABLE_SIZE][PLAYER_COUNT]) {
    int i, j;
    for (i = 0; i < TABLE_SIZE; i++) {
        for (j = 0; j < PLAYER_COUNT; j++) {
            if (board[i][j].score == PLAYER_COUNT) {
                return 1;
            }
        }
    }
    for (i = 0; i < TABLE_SIZE; i++) {
        for (j = 0; j < PLAYER_COUNT; j++) {
            if (board[i][j].score == -PLAYER_COUNT) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    player_t players[PLAYER_COUNT];
    player_t board[TABLE_SIZE][PLAYER_COUNT];

    init_game(players);

    while (1) {
        print_board(board);
        int row, col;
        scanf("%d%d", &row, &col);

        make_move(board, row, col);

        if (check_win(board)) {
            break;
        }
    }

    return 0;
}