//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

// Structure for board
typedef struct board {
    int board[BOARD_SIZE][BOARD_SIZE];
} board_t;

// Function to print the board
void print_board(board_t *board) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board->board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the game is over
int is_game_over(board_t *board) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to check if the player won
int is_player_won(board_t *board, int player) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        if (board->board[i][0] == board->board[i][1] == board->board[i][2] == player) {
            return 1;
        }
        if (board->board[0][i] == board->board[1][i] == board->board[2][i] == player) {
            return 1;
        }
        if (board->board[0][0] == board->board[1][1] == board->board[2][2] == player) {
            return 1;
        }
        if (board->board[2][0] == board->board[1][1] == board->board[0][2] == player) {
            return 1;
        }
    }
    return 0;
}

// Function to check if the computer won
int is_computer_won(board_t *board) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        if (board->board[0][i] == board->board[1][i] == board->board[2][i] == 3) {
            return 1;
        }
        if (board->board[0][i] == board->board[1][i] == board->board[2][i] == 2) {
            return 1;
        }
        if (board->board[0][i] == board->board[1][i] == board->board[2][i] == 1) {
            return 1;
        }
    }
    return 0;
}

// Function to get the next move
int get_next_move(board_t *board) {
    int i, j;
    int move = -1;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j] == 0) {
                move = j;
                break;
            }
        }
        if (move!= -1) {
            break;
        }
    }
    return move;
}

// Function to get the best move
int get_best_move(board_t *board) {
    int i, j;
    int score = -1;
    int best_move = -1;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j] == 0) {
                int score = 0;
                int player = 1;
                if (is_player_won(board, player)) {
                    score = 10;
                } else if (is_computer_won(board)) {
                    score = -10;
                } else if (is_game_over(board)) {
                    score = 0;
                } else {
                    score = get_next_move(board);
                    board->board[i][j] = player;
                    if (is_player_won(board, player)) {
                        score = 10;
                    } else if (is_computer_won(board)) {
                        score = -10;
                    } else if (is_game_over(board)) {
                        score = 0;
                    } else {
                        board->board[i][j] = 0;
                    }
                }
                if (score > score) {
                    score = score;
                    best_move = j;
                }
            }
        }
    }
    return best_move;
}

// Function to play the game
int play_game(board_t *board) {
    int i, j;
    int player = 1;
    while (!is_game_over(board)) {
        if (player == 1) {
            printf("Player 1's turn:\n");
            printf("Choose your move (0, 1 or 2): ");
            int move = get_next_move(board);
            board->board[0][move] = player;
            player = 2;
        } else {
            printf("Computer's turn:\n");
            int move = get_best_move(board);
            board->board[0][move] = 3;
            player = 1;
        }
    }
    if (is_player_won(board, player)) {
        printf("%c wins!\n", player == 1? 'X' : 'O');
    } else if (is_computer_won(board)) {
        printf("Computer wins!\n");
    } else {
        printf("It's a tie!\n");
    }
    print_board(board);
    return 0;
}

int main() {
    board_t board;
    play_game(&board);
    return 0;
}