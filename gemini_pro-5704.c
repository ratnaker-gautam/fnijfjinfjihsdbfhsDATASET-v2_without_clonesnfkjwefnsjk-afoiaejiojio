//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define X 'X'
#define O 'O'
#define EMPTY ' '

typedef struct {
    char board[3][3];
    int player;  // 1 for X, 2 for O
    int winner;  // 0 for no winner, 1 for X, 2 for O
} game_state;

game_state game;

void init_game() {
    int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            game.board[i][j] = EMPTY;
    game.player = 1;
    game.winner = 0;
}

void print_board() {
    int i, j;
    printf("\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf(" %c ", game.board[i][j]);
        }
        printf("\n");
    }
}

int check_winner() {
    int i, j;
    // Check rows
    for (i = 0; i < 3; i++) {
        if (game.board[i][0] != EMPTY &&
            game.board[i][0] == game.board[i][1] &&
            game.board[i][1] == game.board[i][2]) {
            game.winner = game.board[i][0];
            return game.winner;
        }
    }

    // Check columns
    for (i = 0; i < 3; i++) {
        if (game.board[0][i] != EMPTY &&
            game.board[0][i] == game.board[1][i] &&
            game.board[1][i] == game.board[2][i]) {
            game.winner = game.board[0][i];
            return game.winner;
        }
    }

    // Check diagonals
    if (game.board[0][0] != EMPTY &&
        game.board[0][0] == game.board[1][1] &&
        game.board[1][1] == game.board[2][2]) {
        game.winner = game.board[0][0];
        return game.winner;
    }
    if (game.board[0][2] != EMPTY &&
        game.board[0][2] == game.board[1][1] &&
        game.board[1][1] == game.board[2][0]) {
        game.winner = game.board[0][2];
        return game.winner;
    }

    // No winner yet
    return 0;
}

int minimax(int depth, int maximizingPlayer) {
    int i, j;
    int bestScore = -1000;  // Initialize to a very low score
    int score;

    // Check if game is over
    game.winner = check_winner();
    if (game.winner != 0) {
        if (game.winner == X)
            return 10;  // X wins
        else if (game.winner == O)
            return -10;  // O wins
        else
            return 0;  // Tie
    }

    // If maximizing player's turn
    if (maximizingPlayer) {
        // Try all possible moves
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                // If cell is empty, make a move
                if (game.board[i][j] == EMPTY) {
                    game.board[i][j] = X;

                    // Recursively call minimax to find the best score for this move
                    score = minimax(depth + 1, 0);

                    // Undo the move
                    game.board[i][j] = EMPTY;

                    // Update the best score if necessary
                    if (score > bestScore) {
                        bestScore = score;
                    }
                }
            }
        }
    }
    // If minimizing player's turn
    else {
        // Try all possible moves
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                // If cell is empty, make a move
                if (game.board[i][j] == EMPTY) {
                    game.board[i][j] = O;

                    // Recursively call minimax to find the best score for this move
                    score = minimax(depth + 1, 1);

                    // Undo the move
                    game.board[i][j] = EMPTY;

                    // Update the best score if necessary
                    if (score < bestScore) {
                        bestScore = score;
                    }
                }
            }
        }
    }

    return bestScore;
}

void get_best_move() {
    int i, j;
    int bestScore = -1000;  // Initialize to a very low score
    int score;
    int bestMoveX, bestMoveY;

    // If game is over, do nothing
    if (game.winner != 0)
        return;

    // Try all possible moves
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            // If cell is empty, make a move
            if (game.board[i][j] == EMPTY) {
                // Make a move and get the score for this move
                game.board[i][j] = X;
                score = minimax(0, 0);
                game.board[i][j] = EMPTY;

                // Update the best score and the best move if necessary
                if (score > bestScore) {
                    bestScore = score;
                    bestMoveX = i;
                    bestMoveY = j;
                }
            }
        }
    }

    // Make the best move
    game.board[bestMoveX][bestMoveY] = X;
}

int main() {
    int i;
    int x, y;

    init_game();
    print_board();

    while (1) {
        // Get player's move
        printf("Enter your move (row, column): ");
        scanf(" %d %d", &x, &y);
        x--;
        y--;

        // Check if move is valid
        if (x < 0 || x > 2 || y < 0 || y > 2 || game.board[x][y] != EMPTY) {
            printf("Invalid move!\n");
            continue;
        }

        // Make the move
        game.board[x][y] = O;

        // Check if game is over
        game.winner = check_winner();
        if (game.winner != 0) {
            break;
        }

        // Get the best move for the AI
        get_best_move();

        // Check if game is over
        game.winner = check_winner();
        if (game.winner != 0) {
            break;
        }

        // Print the new board
        print_board();
    }

    // Print the winner
    if (game.winner == X)
        printf("X wins!\n");
    else if (game.winner == O)
        printf("O wins!\n");
    else
        printf("Tie!\n");

    return 0;
}