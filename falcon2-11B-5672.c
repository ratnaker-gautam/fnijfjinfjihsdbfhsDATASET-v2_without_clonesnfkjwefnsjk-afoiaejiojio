//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BOARD_SIZE 3
#define EMPTY 0
#define O 1
#define X 2

// A board structure
typedef struct board {
    int board[BOARD_SIZE][BOARD_SIZE];
} board_t;

// Function to print the board
void print_board(board_t *board) {
    printf("-------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("| ");
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board->board[i][j]);
        }
        printf("|\n");
    }
    printf("-------------\n");
}

// Function to check if the game is over
int is_game_over(board_t *board) {
    // Check if any player has won
    if (check_win(board, O)) {
        return 1;
    } else if (check_win(board, X)) {
        return 2;
    } else if (board->board[0][0] == EMPTY && board->board[0][1] == EMPTY && board->board[0][2] == EMPTY) {
        return 3;
    } else if (board->board[1][0] == EMPTY && board->board[1][1] == EMPTY && board->board[1][2] == EMPTY) {
        return 4;
    } else if (board->board[2][0] == EMPTY && board->board[2][1] == EMPTY && board->board[2][2] == EMPTY) {
        return 5;
    } else {
        return 0;
    }
}

// Function to check if a player has won
int check_win(board_t *board, int player) {
    int player_mark = player;
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->board[i][0] == player_mark && board->board[i][1] == player_mark && board->board[i][2] == player_mark) {
            return 1;
        }
    }
    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->board[0][i] == player_mark && board->board[1][i] == player_mark && board->board[2][i] == player_mark) {
            return 1;
        }
    }
    // Check diagonals
    if (board->board[0][0] == player_mark && board->board[1][1] == player_mark && board->board[2][2] == player_mark) {
        return 1;
    } else if (board->board[0][2] == player_mark && board->board[1][1] == player_mark && board->board[2][0] == player_mark) {
        return 1;
    }
    return 0;
}

// Function to make a move
void make_move(board_t *board, int player, int move) {
    if (move >= BOARD_SIZE || move < 0) {
        return;
    }
    board->board[move / BOARD_SIZE][move % BOARD_SIZE] = player;
}

// Function to get a random move
int get_random_move(board_t *board) {
    int move;
    do {
        move = rand() % BOARD_SIZE;
    } while (board->board[move / BOARD_SIZE][move % BOARD_SIZE]!= EMPTY);
    return move;
}

// Function to play the game
int play_game(board_t *board) {
    int player = O; // O is always first player
    int moves_left = BOARD_SIZE * BOARD_SIZE;
    int game_over = 0;
    int winner;

    while (game_over == 0) {
        print_board(board);
        printf("Player %d's turn.\n", player);
        int move;
        if (moves_left > 0) {
            move = get_random_move(board);
            make_move(board, player, move);
            moves_left--;
        } else {
            move = -1;
            printf("Game is a tie!\n");
            game_over = 3;
        }

        winner = is_game_over(board);
        if (winner == 1) {
            printf("Player %d has won!\n", player);
            game_over = 1;
        } else if (winner == 2) {
            printf("Player %d has won!\n", 3 - player);
            game_over = 2;
        } else if (winner == 3) {
            printf("It's a tie!\n");
            game_over = 3;
        }

        player = 3 - player;
        moves_left = BOARD_SIZE * BOARD_SIZE;
    }
    return 0;
}

int main() {
    board_t board;
    srand(time(NULL));

    printf("Welcome to Tic Tac Toe!\n");
    print_board(&board);

    play_game(&board);

    return 0;
}