//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 9
#define NUM_PLAYERS 2

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int num_filled;
} Board;

typedef struct {
    int id;
    int score;
} Player;

// Function to initialize the board
void init_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j] = 0;
        }
    }
    board->num_filled = 0;
}

// Function to print the board
void print_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board->board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a move is valid
int is_valid_move(Board *board, int row, int col, int num) {
    // Check row and column
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board->board[row][i] == num || board->board[i][col] == num) {
            return 0;
        }
    }

    // Check 3x3 box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (board->board[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to make a move
void make_move(Board *board, int row, int col, int num) {
    board->board[row][col] = num;
    board->num_filled++;
}

// Function to check if the board is full
int is_board_full(Board *board) {
    return board->num_filled == BOARD_SIZE * BOARD_SIZE;
}

// Function to check if the board is solved
int is_board_solved(Board *board) {
    return board->num_filled == BOARD_SIZE * BOARD_SIZE && is_valid_move(board, -1, -1, -1);
}

// Function to get the player with the highest score
Player get_winner(Player *players, int num_players) {
    Player winner = players[0];
    for (int i = 1; i < num_players; i++) {
        if (players[i].score > winner.score) {
            winner = players[i];
        }
    }
    return winner;
}

// Main function
int main() {
    // Initialize the board
    Board board;
    init_board(&board);

    // Initialize the players
    Player players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].id = i;
        players[i].score = 0;
    }

    // Game loop
    while (!is_board_full(&board)) {
        // Get the next player's move
        int player_id = 0; // TODO: Implement logic to get the next player's ID
        int row, col, num;
        printf("Player %d, enter your move (row, col, num): ", player_id);
        scanf("%d %d %d", &row, &col, &num);

        // Check if the move is valid
        if (is_valid_move(&board, row, col, num)) {
            // Make the move
            make_move(&board, row, col, num);

            // Update the player's score
            players[player_id].score++;

            // Check if the board is solved
            if (is_board_solved(&board)) {
                // The board is solved, so the game is over
                break;
            }
        } else {
            // The move is invalid, so the player loses their turn
            printf("Invalid move. Try again.\n");
        }
    }

    // Print the final board
    print_board(&board);

    // Get the winner
    Player winner = get_winner(players, NUM_PLAYERS);

    // Print the winner
    printf("Player %d wins!\n", winner.id);

    return 0;
}