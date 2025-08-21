//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 0 for player1 (X), 1 for player2 (O)
} GameState;

// Function to initialize the board
void initialize_board(GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0 && i < 3) {
                game->board[i][j] = 'O'; // Player 1's pieces
            } else if ((i + j) % 2 != 0 && i > 4) {
                game->board[i][j] = 'X'; // Player 2's pieces
            } else {
                game->board[i][j] = '.'; // Empty spaces
            }
        }
    }
    game->turn = 0; // Player 1 starts
}

// Function to print the board
void print_board(const GameState *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a move is valid
int is_valid_move(GameState *game, int start_row, int start_col, int end_row, int end_col) {
    char player_piece = game->turn == 0 ? 'O' : 'X';
    char opponent_piece = game->turn == 0 ? 'X' : 'O';

    // Check if the start position has the player's piece
    if (game->board[start_row][start_col] != player_piece) {
        return 0;
    }

    // Check if the end position is empty
    if (game->board[end_row][end_col] != '.') {
        return 0;
    }

    // Normal move
    if (end_row - start_row == 1 && (end_col - start_col == 1 || end_col - start_col == -1) && game->turn == 0) {
        return 1; // Player 1 moves down
    }
    if (end_row - start_row == -1 && (end_col - start_col == 1 || end_col - start_col == -1) && game->turn == 1) {
        return 1; // Player 2 moves up
    }

    // Check for jumping over opponent's piece
    if ((end_row - start_row == 2 || end_row - start_row == -2) && abs(end_col - start_col) == 2) {
        int jumped_row = (start_row + end_row) / 2;
        int jumped_col = (start_col + end_col) / 2;

        if (game->board[jumped_row][jumped_col] == opponent_piece) {
            return 1; // Valid jump
        }
    }

    return 0;
}

// Function to perform the move
void make_move(GameState *game, int start_row, int start_col, int end_row, int end_col) {
    char player_piece = game->turn == 0 ? 'O' : 'X';
    
    // Move the piece
    game->board[end_row][end_col] = player_piece;
    game->board[start_row][start_col] = '.';

    // Check for jump
    if (abs(end_row - start_row) == 2) {
        int jumped_row = (start_row + end_row) / 2;
        int jumped_col = (start_col + end_col) / 2;
        game->board[jumped_row][jumped_col] = '.'; // Remove the jumped piece
    }
}

// Main game loop
void play_game() {
    GameState game;
    initialize_board(&game);
    int start_row, start_col, end_row, end_col;

    while (1) {
        print_board(&game);
        printf("Player %d's turn (use coordinates like a3 b4): ", game.turn + 1);

        char start[3], end[3];
        scanf("%s %s", start, end);
        
        start_row = start[1] - '1';
        start_col = start[0] - 'a';
        end_row = end[1] - '1';
        end_col = end[0] - 'a';

        if (is_valid_move(&game, start_row, start_col, end_row, end_col)) {
            make_move(&game, start_row, start_col, end_row, end_col);
            game.turn ^= 1; // Switch turns
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Peaceful Checkers Game!\n");
    play_game();
    return 0;
}