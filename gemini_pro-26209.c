//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants for the game board
#define BOARD_SIZE 9
#define EMPTY_CELL 0
#define PLAYER_1 1
#define PLAYER_2 2
#define DRAW 3

// Function prototypes
void print_board(int board[]);
int check_winner(int board[]);
int minimax(int board[], int player);
int best_move(int board[], int player);

// Main function
int main()
{
    // Initialize the random number generator
    srand(time(NULL));

    // Create the game board
    int board[BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = EMPTY_CELL;
    }

    // Get the first player's move
    int player = PLAYER_1;
    printf("Player 1's turn (1-9): ");
    int move;
    scanf("%d", &move);

    // Place the first player's move on the board
    board[move - 1] = player;

    // Play the game until there is a winner or a draw
    while (check_winner(board) == 0) {
        // Get the next player's move
        player = (player == PLAYER_1) ? PLAYER_2 : PLAYER_1;
        printf("Player %d's turn (1-9): ", player);
        scanf("%d", &move);

        // Place the next player's move on the board
        board[move - 1] = player;

        // Check if there is a winner or a draw
        int winner = check_winner(board);
        if (winner != 0) {
            if (winner == DRAW) {
                printf("Draw!\n");
            } else {
                printf("Player %d wins!\n", winner);
            }
            break;
        }
    }

    return 0;
}

// Function to print the game board
void print_board(int board[])
{
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i] == EMPTY_CELL) {
            printf(" ");
        } else if (board[i] == PLAYER_1) {
            printf("X");
        } else if (board[i] == PLAYER_2) {
            printf("O");
        }
        if ((i + 1) % 3 == 0) {
            printf("\n");
        } else {
            printf(" | ");
        }
    }
}

// Function to check if there is a winner
int check_winner(int board[])
{
    // Check the rows
    for (int i = 0; i < 3; i++) {
        if (board[i * 3] == board[i * 3 + 1] && board[i * 3 + 1] == board[i * 3 + 2] && board[i * 3] != EMPTY_CELL) {
            return board[i * 3];
        }
    }

    // Check the columns
    for (int i = 0; i < 3; i++) {
        if (board[i] == board[i + 3] && board[i + 3] == board[i + 6] && board[i] != EMPTY_CELL) {
            return board[i];
        }
    }

    // Check the diagonals
    if (board[0] == board[4] && board[4] == board[8] && board[0] != EMPTY_CELL) {
        return board[0];
    }
    if (board[2] == board[4] && board[4] == board[6] && board[2] != EMPTY_CELL) {
        return board[2];
    }

    // Check for a draw
    int empty_cells = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i] == EMPTY_CELL) {
            empty_cells++;
        }
    }
    if (empty_cells == 0) {
        return DRAW;
    }

    // No winner or draw yet
    return 0;
}

// Function to implement the minimax algorithm
int minimax(int board[], int player)
{
    // Check if there is a winner or a draw
    int winner = check_winner(board);
    if (winner != 0) {
        if (winner == DRAW) {
            return 0;
        } else if (winner == player) {
            return 1;
        } else {
            return -1;
        }
    }

    // Get the list of possible moves
    int possible_moves[BOARD_SIZE];
    int num_possible_moves = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i] == EMPTY_CELL) {
            possible_moves[num_possible_moves++] = i;
        }
    }

    // Evaluate each possible move
    int best_score = (player == PLAYER_1) ? -2 : 2;
    for (int i = 0; i < num_possible_moves; i++) {
        // Make the move
        board[possible_moves[i]] = player;

        // Get the score of the move
        int score = minimax(board, (player == PLAYER_1) ? PLAYER_2 : PLAYER_1);

        // Undo the move
        board[possible_moves[i]] = EMPTY_CELL;

        // Update the best score
        if (player == PLAYER_1) {
            if (score > best_score) {
                best_score = score;
            }
        } else {
            if (score < best_score) {
                best_score = score;
            }
        }
    }

    return best_score;
}

// Function to get the best move for the current player
int best_move(int board[], int player)
{
    // Get the list of possible moves
    int possible_moves[BOARD_SIZE];
    int num_possible_moves = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i] == EMPTY_CELL) {
            possible_moves[num_possible_moves++] = i;
        }
    }

    // Evaluate each possible move
    int best_score = (player == PLAYER_1) ? -2 : 2;
    int best_move = -1;
    for (int i = 0; i < num_possible_moves; i++) {
        // Make the move
        board[possible_moves[i]] = player;

        // Get the score of the move
        int score = minimax(board, (player == PLAYER_1) ? PLAYER_2 : PLAYER_1);

        // Undo the move
        board[possible_moves[i]] = EMPTY_CELL;

        // Update the best score and move
        if (player == PLAYER_1) {
            if (score > best_score) {
                best_score = score;
                best_move = possible_moves[i];
            }
        } else {
            if (score < best_score) {
                best_score = score;
                best_move = possible_moves[i];
            }
        }
    }

    return best_move;
}