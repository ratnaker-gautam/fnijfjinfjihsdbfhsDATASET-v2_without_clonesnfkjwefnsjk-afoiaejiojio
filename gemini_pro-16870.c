//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3
#define PLAYER_1 1
#define PLAYER_2 2
#define NO_PLAYER 0

int board[SIZE][SIZE];
int current_player;
int winner;

void init_game() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = NO_PLAYER;
        }
    }
    current_player = PLAYER_1;
    winner = NO_PLAYER;
}

void print_board() {
    int i, j;
    printf("\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER_1) {
                printf("X ");
            } else if (board[i][j] == PLAYER_2) {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int check_winner() {
    int i, j;

    // Check rows
    for (i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != NO_PLAYER) {
            return board[i][0];
        }
    }

    // Check columns
    for (j = 0; j < SIZE; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != NO_PLAYER) {
            return board[0][j];
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != NO_PLAYER) {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != NO_PLAYER) {
        return board[0][2];
    }

    return NO_PLAYER;
}

int minimax(int depth, int alpha, int beta, int maximizing_player) {
    int i, j;
    int best_score;
    int score;

    // Check if the game is over
    winner = check_winner();
    if (winner != NO_PLAYER) {
        if (winner == PLAYER_1) {
            return -1;
        } else if (winner == PLAYER_2) {
            return 1;
        } else {
            return 0;
        }
    }

    // Check if the current player is maximizing or minimizing
    if (maximizing_player) {
        best_score = -1000;  // Set the best score to a very low value
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                // Check if the cell is empty
                if (board[i][j] == NO_PLAYER) {
                    // Make a move
                    board[i][j] = PLAYER_1;
                    // Recursively call minimax to find the best score for the next player
                    score = minimax(depth + 1, alpha, beta, !maximizing_player);
                    // Undo the move
                    board[i][j] = NO_PLAYER;
                    // Update the best score if necessary
                    if (score > best_score) {
                        best_score = score;
                        alpha = best_score;
                    }
                    if (alpha >= beta) {
                        // Beta cut-off
                        return best_score;
                    }
                }
            }
        }
    } else {
        best_score = 1000;  // Set the best score to a very high value
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                // Check if the cell is empty
                if (board[i][j] == NO_PLAYER) {
                    // Make a move
                    board[i][j] = PLAYER_2;
                    // Recursively call minimax to find the best score for the next player
                    score = minimax(depth + 1, alpha, beta, !maximizing_player);
                    // Undo the move
                    board[i][j] = NO_PLAYER;
                    // Update the best score if necessary
                    if (score < best_score) {
                        best_score = score;
                        beta = best_score;
                    }
                    if (alpha >= beta) {
                        // Alpha cut-off
                        return best_score;
                    }
                }
            }
        }
    }

    return best_score;
}

void ai_move() {
    int i, j;
    int best_score;
    int score;
    int best_move_i;
    int best_move_j;

    // Set the best score to a very low value
    best_score = -1000;

    // Loop through all the empty cells
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            // Check if the cell is empty
            if (board[i][j] == NO_PLAYER) {
                // Make a move
                board[i][j] = PLAYER_2;
                // Recursively call minimax to find the best score for the next player
                score = minimax(0, -1000, 1000, !current_player);
                // Undo the move
                board[i][j] = NO_PLAYER;
                // Update the best score if necessary
                if (score > best_score) {
                    best_score = score;
                    best_move_i = i;
                    best_move_j = j;
                }
            }
        }
    }

    // Make the best move
    board[best_move_i][best_move_j] = PLAYER_2;
}

int main() {
    int i, j;
    int game_over;

    // Initialize the game
    init_game();

    // Print the initial board
    print_board();

    // Loop until the game is over
    game_over = 0;
    while (!game_over) {
        // Get the current player's move
        if (current_player == PLAYER_1) {
            printf("Player 1's turn (X): ");
            scanf("%d %d", &i, &j);
            i--;
            j--;
            while (i < 0 || i >= SIZE || j < 0 || j >= SIZE || board[i][j] != NO_PLAYER) {
                printf("Invalid move. Try again: ");
                scanf("%d %d", &i, &j);
                i--;
                j--;
            }
            board[i][j] = PLAYER_1;
        } else {
            ai_move();
        }

        // Check if the game is over
        winner = check_winner();
        if (winner != NO_PLAYER) {
            game_over = 1;
        }

        // Print the board
        print_board();

        // Switch the current player
        current_player = (current_player == PLAYER_1) ? PLAYER_2 : PLAYER_1;
    }

    // Print the winner
    if (winner == PLAYER_1) {
        printf("Player 1 wins!\n");
    } else if (winner == PLAYER_2) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie game!\n");
    }

    return 0;
}