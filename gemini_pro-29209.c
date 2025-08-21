//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: introspective
// A ruminative AI's introspection and chess mastery

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Board representation and move generation
char board[8][8];
int moves[256];
int num_moves;

// Introspective musings
char thoughts[256];

// Evaluation and search
int eval();
int minimax(int depth);

int main() {
    // Initialize board and introspections
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = '.';
        }
    }
    strcpy(thoughts, "");

    // Ponder and determine first move
    num_moves = generate_moves();
    int best_move = minimax(3);

    // Articulate reasons for move selection
    sprintf(thoughts, "I chose %c%c because...",
            "abcdefgh"[moves[best_move] % 8],
            "12345678"[moves[best_move] / 8]);
    eval();
    strcat(thoughts, " and it leads to a favorable position.");

    // Execute move and convey introspection
    board[moves[best_move] / 8][moves[best_move] % 8] = 'X';
    printf("%s\n", thoughts);

    return 0;
}

int eval() {
    // Assess board position and return score
    int score = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == 'X') score++;
            else if (board[i][j] == 'O') score--;
        }
    }
    return score;
}

int minimax(int depth) {
    // Recursive search for best move
    if (depth == 0 || num_moves == 0) {
        return eval();
    }

    int best_score = -10000;
    int best_move_idx = -1;
    for (int i = 0; i < num_moves; i++) {
        // Make a hypothetical move
        char tmp = board[moves[i] / 8][moves[i] % 8];
        board[moves[i] / 8][moves[i] % 8] = 'X';

        // Recursively search from opponent's perspective
        int score = -minimax(depth - 1);

        // Undo the move
        board[moves[i] / 8][moves[i] % 8] = tmp;

        // Update best move and score if necessary
        if (score > best_score) {
            best_score = score;
            best_move_idx = i;
        }
    }

    return best_score;
}

int generate_moves() {
    // Identify all valid moves
    num_moves = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == '.') {
                // Check for potential moves in all directions
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (dx == 0 && dy == 0) continue;
                        int x = i + dx, y = j + dy;
                        while (x >= 0 && x < 8 && y >= 0 && y < 8) {
                            if (board[x][y] == 'O') {
                                // Found a valid move by capturing an opponent's piece
                                moves[num_moves++] = i * 8 + j;
                                break;
                            } else if (board[x][y] == 'X') {
                                // Hit a friendly piece, stop searching this direction
                                break;
                            }
                            x += dx; y += dy;
                        }
                    }
                }
            }
        }
    }
    return num_moves;
}