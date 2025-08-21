//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#define SIZE 8

char board[SIZE][SIZE];
const char pieces[] = " rnbqkpRNBQKP ";
const char empty = '.';

void init_board() {
    const char *initial = 
        "rnbqkbnr"
        "pppppppp"
        "........"
        "........"
        "........"
        "........"
        "PPPPPPPP"
        "RNBQKBNR";
    memcpy(board, initial, SIZE * SIZE);
}

void print_board() {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

bool move_piece(int src_x, int src_y, int dest_x, int dest_y) {
    if (src_x < 0 || src_x >= SIZE || src_y < 0 || src_y >= SIZE ||
        dest_x < 0 || dest_x >= SIZE || dest_y < 0 || dest_y >= SIZE) {
        return false;
    }
    if (board[src_x][src_y] == empty) {
        return false;
    }
    // Add simplistic move validity checks here
    board[dest_x][dest_y] = board[src_x][src_y];
    board[src_x][src_y] = empty;
    return true;
}

int evaluate_board() {
    int score = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            switch (board[i][j]) {
                case 'p': score -= 1; break; // pawn
                case 'r': score -= 5; break; // rook
                case 'n': score -= 3; break; // knight
                case 'b': score -= 3; break; // bishop
                case 'q': score -= 9; break; // queen
                case 'k': score -= 100; break; // king
                case 'P': score += 1; break; // pawn
                case 'R': score += 5; break; // rook
                case 'N': score += 3; break; // knight
                case 'B': score += 3; break; // bishop
                case 'Q': score += 9; break; // queen
                case 'K': score += 100; break; // king
            }
        }
    }
    return score;
}

void execute_ai_move() {
    int best_score = -10000;
    int best_x = -1, best_y = -1, best_dest_x, best_dest_y;

    for (int x = 0; x < SIZE; x++) {
        for (int y = 0; y < SIZE; y++) {
            if (board[x][y] >= 'A' && board[x][y] <= 'Z') { // AI pieces only
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (dx != 0 || dy != 0) {
                            int dest_x = x + dx;
                            int dest_y = y + dy;
                            if (move_piece(x, y, dest_x, dest_y)) {
                                int score = evaluate_board();
                                if (score > best_score) {
                                    best_score = score;
                                    best_x = x;
                                    best_y = y;
                                    best_dest_x = dest_x;
                                    best_dest_y = dest_y;
                                }
                                // Undo move
                                board[x][y] = board[dest_x][dest_y];
                                board[dest_x][dest_y] = empty;
                            }
                        }
                    }
                }
            }
        }
    }
    
    if (best_x != -1) {
        move_piece(best_x, best_y, best_dest_x, best_dest_y);
        printf("AI moves from (%d, %d) to (%d, %d)\n", best_x, best_y, best_dest_x, best_dest_y);
    }
}

void play_game() {
    init_board();
    while (true) {
        print_board();
        char src_col, dest_col;
        int src_row, dest_row;
        printf("Your move (e.g., e2 e4): ");
        
        // Read move
        if (scanf(" %c%d %c%d", &src_col, &src_row, &dest_col, &dest_row) != 4) {
            printf("Invalid Input\n");
            return;
        }

        int src_x = 8 - src_row;
        int src_y = src_col - 'a';
        int dest_x = 8 - dest_row;
        int dest_y = dest_col - 'a';

        if (!move_piece(src_x, src_y, dest_x, dest_y)) {
            printf("Invalid move, try again.\n");
            continue;
        }

        execute_ai_move();
    }
}

int main() {
    play_game();
    return 0;
}