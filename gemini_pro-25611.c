//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define NUM_PLAYERS 2

typedef struct {
    int x;
    int y;
} position;

typedef struct {
    char piece;
    position pos;
} piece;

typedef struct {
    char name[20];
    piece pieces[BOARD_SIZE * BOARD_SIZE];
} player;

player players[NUM_PLAYERS];
char board[BOARD_SIZE][BOARD_SIZE];
int current_player;

void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int make_move(player *p, position pos) {
    if (board[pos.x][pos.y] != '-') {
        return 0;
    }

    p->pieces[pos.x * BOARD_SIZE + pos.y].pos = pos;
    board[pos.x][pos.y] = p->pieces[pos.x * BOARD_SIZE + pos.y].piece;

    return 1;
}

int check_win(player *p) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == p->pieces[i * BOARD_SIZE + j].piece) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            if (board[i][j] == p->pieces[i * BOARD_SIZE + j].piece) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][i] == p->pieces[i * BOARD_SIZE + i].piece) {
            count++;
        }
    }
    if (count == BOARD_SIZE) {
        return 1;
    }

    count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][BOARD_SIZE - 1 - i] == p->pieces[i * BOARD_SIZE + BOARD_SIZE - 1 - i].piece) {
            count++;
        }
    }
    if (count == BOARD_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = '-';
        }
    }

    // Initialize the players
    strcpy(players[0].name, "Player 1");
    players[0].pieces[0].piece = 'X';
    players[1].pieces[0].piece = 'O';

    // Game loop
    while (1) {
        // Print the board
        print_board();

        // Get the current player's move
        position pos;
        printf("%s's turn. Enter a move (x,y): ", players[current_player].name);
        scanf("%d %d", &pos.x, &pos.y);

        // Make the move
        if (make_move(&players[current_player], pos)) {
            // Check if the player has won
            if (check_win(&players[current_player])) {
                printf("%s wins!\n", players[current_player].name);
                break;
            }

            // Switch to the other player
            current_player = (current_player + 1) % NUM_PLAYERS;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}