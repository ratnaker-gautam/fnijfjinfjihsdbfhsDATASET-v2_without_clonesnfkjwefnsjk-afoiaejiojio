//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: paranoid
// Tic Tac Toe AI in a paranoid style
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to check if the game is over
int check_game_over(char board[3][3]) {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    // Check for draw
    int draw = 1;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                draw = 0;
                break;
            }
        }
    }
    if (draw) {
        return 2;
    }

    return 0;
}

// Function to print the board
void print_board(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to play a move
void play_move(char board[3][3], char player, int move) {
    if (player == 'X') {
        board[move / 3][move % 3] = 'X';
    } else {
        board[move / 3][move % 3] = 'O';
    }
}

// Function to make a random move
void random_move(char board[3][3], char player) {
    int move = rand() % 9;
    play_move(board, player, move);
}

// Function to make a paranoid move
void paranoid_move(char board[3][3], char player) {
    // Check if the game is over
    int game_over = check_game_over(board);
    if (game_over) {
        return;
    }

    // Check if the player has a winning move
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = player;
                if (check_game_over(board)) {
                    return;
                } else {
                    board[i][j] = ' ';
                }
            }
        }
    }

    // Check if the opponent has a winning move
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = (player == 'X') ? 'O' : 'X';
                if (check_game_over(board)) {
                    return;
                } else {
                    board[i][j] = ' ';
                }
            }
        }
    }

    // Make a random move
    random_move(board, player);
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize the board
    char board[3][3] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    };

    // Play the game
    int turn = 0;
    while (1) {
        // Print the board
        print_board(board);

        // Make a move
        if (turn % 2 == 0) {
            paranoid_move(board, 'X');
        } else {
            paranoid_move(board, 'O');
        }

        // Check if the game is over
        int game_over = check_game_over(board);
        if (game_over == 1) {
            printf("Game over!\n");
            break;
        } else if (game_over == 2) {
            printf("Draw!\n");
            break;
        }

        // Increment the turn
        turn++;
    }

    return 0;
}