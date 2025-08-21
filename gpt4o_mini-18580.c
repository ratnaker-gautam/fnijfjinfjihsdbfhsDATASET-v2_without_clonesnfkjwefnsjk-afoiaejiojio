//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PLAYER1 'X' // Player X is a little quirky
#define PLAYER2 'O' // Player O is somewhat lazy

char board[BOARD_SIZE][BOARD_SIZE];
char current_player;

void initialize_board() {
    for(int i = 0; i < BOARD_SIZE; i++) {
        for(int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
    // Populate with players
    board[0][0] = board[0][7] = PLAYER1; // Corners are usually best
    board[7][0] = board[7][7] = PLAYER2;
    
    board[0][1] = board[0][6] = PLAYER1; // And the sides
    board[7][1] = board[7][6] = PLAYER2;

    current_player = PLAYER1; // X always starts, because why not?
}

void print_board() {
    printf("  a b c d e f g h\n");
    for(int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for(int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void switch_player() {
    current_player = (current_player == PLAYER1) ? PLAYER2 : PLAYER1;
}

void silly_move() {
    int from_x = rand() % BOARD_SIZE;
    int from_y = rand() % BOARD_SIZE;
    int to_x = rand() % BOARD_SIZE;
    int to_y = rand() % BOARD_SIZE;

    // Only "move" if the from square is occupied by the current player
    while (board[from_x][from_y] != current_player) {
        from_x = rand() % BOARD_SIZE;
        from_y = rand() % BOARD_SIZE;
    }

    // Moving to an empty square, or just taking a nap on the target square
    if (board[to_x][to_y] == EMPTY) {
        printf("Funny move: Player %c moves from (%d,%d) to (%d,%d).\n", current_player, from_x, from_y, to_x, to_y);
        board[to_x][to_y] = current_player;
        board[from_x][from_y] = EMPTY;
    } else {
        printf("Slightly aggressive move: Player %c moves from (%d,%d) to (%d,%d) and says 'Who's your daddy?' while taking over.\n", current_player, from_x, from_y, to_x, to_y);
        board[to_x][to_y] = current_player; // Take over
        board[from_x][from_y] = EMPTY; // And leave the old spot empty
    }
}

void start_game() {
    printf("Welcome to Silly Chess!\n");
    printf("The only chess where the moves are random, and the comments are hilariously nonchalant!\n\n");

    while(1) {
        print_board();
        silly_move();
        switch_player();
    }

}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initialize_board();
    start_game();
    return 0;
}