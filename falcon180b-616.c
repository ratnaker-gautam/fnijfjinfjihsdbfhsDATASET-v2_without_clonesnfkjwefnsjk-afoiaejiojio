//Falcon-180B DATASET v1.0 Category: Table Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_PLAYERS 2
#define EMPTY_CELL '.'
#define PLAYER1_CELL 'X'
#define PLAYER2_CELL 'O'

// Function to print the game board
void print_board(char board[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if the game is over
int is_game_over(char board[MAX_ROWS][MAX_COLS]) {
    // Check rows
    for (int i = 0; i < MAX_ROWS; i++) {
        if (board[i][0]!= EMPTY_CELL && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return 1;
    }

    // Check columns
    for (int j = 0; j < MAX_COLS; j++) {
        if (board[0][j]!= EMPTY_CELL && board[0][j] == board[1][j] && board[1][j] == board[2][j])
            return 1;
    }

    // Check diagonals
    if (board[0][0]!= EMPTY_CELL && board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return 1;
    if (board[0][2]!= EMPTY_CELL && board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return 1;

    return 0;
}

// Function to check if a move is valid
int is_move_valid(char board[MAX_ROWS][MAX_COLS], int row, int col) {
    if (row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS && board[row][col] == EMPTY_CELL)
        return 1;
    return 0;
}

// Function to make a move
void make_move(char board[MAX_ROWS][MAX_COLS], int player, int row, int col) {
    if (is_move_valid(board, row, col)) {
        if (player == 1)
            board[row][col] = PLAYER1_CELL;
        else
            board[row][col] = PLAYER2_CELL;
    }
}

// Function to get a move from the user
void get_move(char board[MAX_ROWS][MAX_COLS], int player) {
    int row, col;
    printf("Player %d, enter your move (row and column): ", player);
    scanf("%d %d", &row, &col);
    make_move(board, player, row, col);
}

// Function to play the game
void play_game(char board[MAX_ROWS][MAX_COLS]) {
    int player = 1;
    int moves = 0;

    while (!is_game_over(board)) {
        printf("\n");
        print_board(board);
        printf("\n");
        get_move(board, player);
        moves++;

        if (is_game_over(board)) {
            printf("Game over! Player %d wins!\n", player);
            break;
        }

        player = (player == 1)? 2 : 1;
    }

    if (moves == 9)
        printf("It's a draw!\n");
}

int main() {
    srand(time(NULL));

    char board[MAX_ROWS][MAX_COLS] = {{EMPTY_CELL}};

    play_game(board);

    return 0;
}