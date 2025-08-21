//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TABLE_ROWS 10
#define TABLE_COLS 10
#define PLAYER_MARK 'X'
#define COMPUTER_MARK 'O'

// Structure to store the game board
typedef struct {
    char board[TABLE_ROWS][TABLE_COLS];
    int turn;
} game_board;

// Function to print the game board
void print_board(game_board *board) {
    int i, j;

    printf("Game Board:\n");
    for (i = 0; i < TABLE_ROWS; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            printf("%c ", board->board[i][j]);
        }
        printf("\n");
    }
}

// Function to get player input
char get_player_input(game_board *board) {
    int row, col;
    char input;

    printf("Enter row (1-%d) and col (1-%d): ", TABLE_ROWS, TABLE_COLS);
    scanf("%d%d", &row, &col);

    if (row < 1 || row > TABLE_ROWS || col < 1 || col > TABLE_COLS) {
        printf("Invalid input. Try again.\n");
        return '\0';
    }

    input = board->board[row][col];
    return input;
}

// Function to make a move
void make_move(game_board *board, char player) {
    int row, col;

    // Get the player's input
    row = get_player_input(board);
    col = get_player_input(board);

    // Check if the move is valid
    if (row < 1 || row > TABLE_ROWS || col < 1 || col > TABLE_COLS) {
        printf("Invalid move. Try again.\n");
        return;
    }

    // Make the move
    board->board[row][col] = player;

    // Update the turn
    board->turn = (board->turn == PLAYER_MARK) ? COMPUTER_MARK : PLAYER_MARK;
}

// Function to play the game
void play_game(game_board *board) {
    int i, j;

    // Print the game board
    print_board(board);

    // Start the game
    board->turn = PLAYER_MARK;

    // Loop until the game is over
    for (i = 0; i < TABLE_ROWS; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            // Make a move
            make_move(board, board->turn);

            // Check if the game is over
            if (check_game_over(board)) {
                break;
            }
        }
    }

    // Print the final board
    print_board(board);
}

// Function to check if the game is over
int check_game_over(game_board *board) {
    int i, j;

    // Check if any row, column, or diagonal has a winning combination
    for (i = 0; i < TABLE_ROWS; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            if (board->board[i][j] == board->board[i][j+1] &&
                    board->board[i][j+1] == board->board[i+1][j+1]) {
                return 1; // Row win
            }
        }
    }

    for (i = 0; i < TABLE_ROWS; i++) {
        if (board->board[i][0] == board->board[i][1] &&
                board->board[i][1] == board->board[i][2]) {
            return 1; // Column win
        }
    }

    for (i = 0; i < TABLE_ROWS; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            if (board->board[i][j] == board->board[i+1][j] &&
                    board->board[i+1][j] == board->board[i+2][j]) {
                return 1; // Diagonal win
            }
        }
    }

    return 0; // Game is not over
}

int main() {
    game_board board;

    // Initialize the game board
    for (int i = 0; i < TABLE_ROWS; i++) {
        for (int j = 0; j < TABLE_COLS; j++) {
            board.board[i][j] = ' ';
        }
    }

    // Start the game
    play_game(&board);

    return 0;
}