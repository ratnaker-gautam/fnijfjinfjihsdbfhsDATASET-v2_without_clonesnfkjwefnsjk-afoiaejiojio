//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game board dimensions
#define ROWS 6
#define COLS 7

// Player types
#define PLAYER1 1
#define PLAYER2 2

// Game states
#define GAME_IN_PROGRESS 0
#define PLAYER1_WIN 1
#define PLAYER2_WIN 2
#define TIE 3

// Function prototypes
void initialize_board(int board[][COLS]);
void print_board(int board[][COLS]);
int get_player_choice(int player);
int drop_piece(int board[][COLS], int player, int col);
int check_for_win(int board[][COLS], int player);
int check_for_tie(int board[][COLS]);
void play_game();

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    play_game();

    return 0;
}

// Initializes the game board
void initialize_board(int board[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

// Prints the game board
void print_board(int board[][COLS]) {
    printf("\n");
    for (int i = ROWS - 1; i >= 0; i--) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                printf(" . ");
            } else if (board[i][j] == PLAYER1) {
                printf(" X ");
            } else if (board[i][j] == PLAYER2) {
                printf(" O ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Gets the player's choice of column to drop a piece into
int get_player_choice(int player) {
    int choice;
    do {
        printf("Player %d, choose a column (1-%d): ", player, COLS);
        scanf("%d", &choice);
    } while (choice < 1 || choice > COLS);
    return choice - 1;
}

// Drops a piece into the specified column
int drop_piece(int board[][COLS], int player, int col) {
    for (int i = ROWS - 1; i >= 0; i--) {
        if (board[i][col] == 0) {
            board[i][col] = player;
            return i;
        }
    }
    return -1; // Column is full
}

// Checks for a win
int check_for_win(int board[][COLS], int player) {
    // Check for horizontal win
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS - 3; j++) {
            if (board[i][j] == player &&
                board[i][j + 1] == player &&
                board[i][j + 2] == player &&
                board[i][j + 3] == player) {
                return 1;
            }
        }
    }

    // Check for vertical win
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == player &&
                board[i + 1][j] == player &&
                board[i + 2][j] == player &&
                board[i + 3][j] == player) {
                return 1;
            }
        }
    }

    // Check for diagonal win
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 0; j < COLS - 3; j++) {
            if (board[i][j] == player &&
                board[i + 1][j + 1] == player &&
                board[i + 2][j + 2] == player &&
                board[i + 3][j + 3] == player) {
                return 1;
            }
        }
    }

    // Check for anti-diagonal win
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 3; j < COLS; j++) {
            if (board[i][j] == player &&
                board[i + 1][j - 1] == player &&
                board[i + 2][j - 2] == player &&
                board[i + 3][j - 3] == player) {
                return 1;
            }
        }
    }

    return 0;
}

// Checks for a tie
int check_for_tie(int board[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Plays the game
void play_game() {
    int board[ROWS][COLS];
    int player = PLAYER1;
    int game_state = GAME_IN_PROGRESS;

    // Initialize the game board
    initialize_board(board);

    // Print the game board
    print_board(board);

    // While the game is in progress
    while (game_state == GAME_IN_PROGRESS) {
        // Get the player's choice
        int choice = get_player_choice(player);

        // Drop the piece
        int row = drop_piece(board, player, choice);

        // Check for a win
        game_state = check_for_win(board, player);

        // Check for a tie
        if (game_state == GAME_IN_PROGRESS) {
            game_state = check_for_tie(board);
        }

        // Print the game board
        print_board(board);

        // Switch players
        player = (player == PLAYER1) ? PLAYER2 : PLAYER1;
    }

    // Print the game result
    if (game_state == PLAYER1_WIN) {
        printf("Player 1 wins!\n");
    } else if (game_state == PLAYER2_WIN) {
        printf("Player 2 wins!\n");
    } else if (game_state == TIE) {
        printf("Tie!\n");
    }
}