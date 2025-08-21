//GEMINI-pro DATASET v1.0 Category: Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the game board size
#define BOARD_SIZE 8

// Define the player symbols
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Define the game state
typedef enum {
    GAME_STATE_IN_PROGRESS,
    GAME_STATE_PLAYER_X_WIN,
    GAME_STATE_PLAYER_O_WIN,
    GAME_STATE_TIE
} game_state;

// Define the game board
char board[BOARD_SIZE][BOARD_SIZE];

// Function to initialize the game board
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

// Function to print the game board
void print_board() {
    printf("   ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a player has won
game_state check_win() {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0] == PLAYER_X ? GAME_STATE_PLAYER_X_WIN : GAME_STATE_PLAYER_O_WIN;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return board[0][j] == PLAYER_X ? GAME_STATE_PLAYER_X_WIN : GAME_STATE_PLAYER_O_WIN;
        }
    }

    // Check diagonals
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0] == PLAYER_X ? GAME_STATE_PLAYER_X_WIN : GAME_STATE_PLAYER_O_WIN;
    }

    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2] == PLAYER_X ? GAME_STATE_PLAYER_X_WIN : GAME_STATE_PLAYER_O_WIN;
    }

    // Check for a tie
    int num_empty_cells = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                num_empty_cells++;
            }
        }
    }

    if (num_empty_cells == 0) {
        return GAME_STATE_TIE;
    }

    // No winner or tie yet
    return GAME_STATE_IN_PROGRESS;
}

// Function to get the next move from the player
void get_player_move(char player_symbol, int *move_row, int *move_col) {
    int row, col;

    do {
        printf("Player %c, enter your move (row, col): ", player_symbol);
        scanf("%d %d", &row, &col);
    } while (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE || board[row][col] != ' ');

    *move_row = row;
    *move_col = col;
}

// Function to make a move on the game board
void make_move(char player_symbol, int row, int col) {
    board[row][col] = player_symbol;
}

// Main game loop
int main() {
    // Initialize the game board
    init_board();

    // Set the current player to X
    char current_player = PLAYER_X;

    // Main game loop
    while (1) {
        // Print the game board
        print_board();

        // Get the next move from the player
        int move_row, move_col;
        get_player_move(current_player, &move_row, &move_col);

        // Make the move on the game board
        make_move(current_player, move_row, move_col);

        // Check if the game has been won or tied
        game_state state = check_win();

        // Print the game state
        switch (state) {
            case GAME_STATE_IN_PROGRESS:
                // Switch to the other player
                current_player = current_player == PLAYER_X ? PLAYER_O : PLAYER_X;
                break;
            case GAME_STATE_PLAYER_X_WIN:
                printf("Player X has won!\n");
                return 0;
            case GAME_STATE_PLAYER_O_WIN:
                printf("Player O has won!\n");
                return 0;
            case GAME_STATE_TIE:
                printf("The game is a tie!\n");
                return 0;
        }
    }

    return 0;
}