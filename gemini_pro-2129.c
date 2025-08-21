//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define N 3
#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

typedef struct {
    int value;
    int x;
    int y;
} move;

int evaluate(char board[N][N]) {
    // Check rows for win
    for (int i = 0; i < N; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            if (board[i][0] == PLAYER1) {
                return 10;
            } else if (board[i][0] == PLAYER2) {
                return -10;
            }
        }
    }

    // Check columns for win
    for (int j = 0; j < N; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            if (board[0][j] == PLAYER1) {
                return 10;
            } else if (board[0][j] == PLAYER2) {
                return -10;
            }
        }
    }

    // Check diagonals for win
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == PLAYER1) {
            return 10;
        } else if (board[0][0] == PLAYER2) {
            return -10;
        }
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == PLAYER1) {
            return 10;
        } else if (board[0][2] == PLAYER2) {
            return -10;
        }
    }

    // Check for draw
    int count = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] != EMPTY) {
                count++;
            }
        }
    }
    if (count == N * N) {
        return 0;
    }

    // No win or draw, continue game
    return INT_MIN;
}

move minimax(char board[N][N], int depth, int player) {
    // Generate all possible moves
    int moves[N * N];
    int num_moves = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == EMPTY) {
                moves[num_moves] = i * N + j;
                num_moves++;
            }
        }
    }

    // Evaluate all possible moves
    int scores[num_moves];
    for (int i = 0; i < num_moves; i++) {
        // Make the move
        int x = moves[i] / N;
        int y = moves[i] % N;
        board[x][y] = player;

        // Evaluate the board
        scores[i] = evaluate(board);

        // Undo the move
        board[x][y] = EMPTY;
    }

    // Find the best move
    int best_score = INT_MIN;
    int best_move = -1;
    for (int i = 0; i < num_moves; i++) {
        if (scores[i] > best_score) {
            best_score = scores[i];
            best_move = moves[i];
        }
    }

    // Return the best move
    move best_move_struct;
    best_move_struct.value = best_score;
    best_move_struct.x = best_move / N;
    best_move_struct.y = best_move % N;
    return best_move_struct;
}

void play_game() {
    char board[N][N];

    // Initialize the board
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = EMPTY;
        }
    }

    // Play the game
    int player = PLAYER1;
    while (1) {
        // Print the board
        printf("\n");
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Get the move from the player
        int x, y;
        if (player == PLAYER1) {
            printf("Player 1 (X), enter your move (row, column): ");
            scanf("%d %d", &x, &y);
        } else {
            // Get the move from the AI
            move ai_move = minimax(board, 0, player);
            x = ai_move.x;
            y = ai_move.y;
            printf("AI Player 2 (O), move: (%d, %d)\n", x, y);
        }

        // Make the move
        board[x][y] = player;

        // Evaluate the board
        int score = evaluate(board);

        // Check for win or draw
        if (score == 10) {
            printf("Player 1 (X) wins!\n");
            break;
        } else if (score == -10) {
            printf("Player 2 (O) wins!\n");
            break;
        } else if (score == 0) {
            printf("Draw!\n");
            break;
        }

        // Switch players
        player = player == PLAYER1 ? PLAYER2 : PLAYER1;
    }
}

int main() {
    play_game();
    return 0;
}