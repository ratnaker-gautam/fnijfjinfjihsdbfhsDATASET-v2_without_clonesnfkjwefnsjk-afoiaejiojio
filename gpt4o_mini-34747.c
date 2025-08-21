//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define SIZE 8

char board[SIZE][SIZE];
char player = 'X', opponent = 'O';

void initialize_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == 1) board[i][j] = opponent;
            else if (i == 6) board[i][j] = player;
            else board[i][j] = ' ';
        }
    }
    board[3][3] = board[4][4] = opponent;
    board[3][4] = board[4][3] = player;
}

void print_board() {
    printf("  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c|", board[i][j]);
        }
        printf("\n +----------------\n");
    }
}

bool is_valid_move(int row, int col, char currentPlayer) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != ' ') return false;

    char opponentPiece = (currentPlayer == player) ? opponent : player;
    bool valid = false;

    for (int dRow = -1; dRow <= 1; dRow++) {
        for (int dCol = -1; dCol <= 1; dCol++) {
            if (dRow == 0 && dCol == 0) continue;

            int r = row + dRow, c = col + dCol;
            bool hasOpponentPiece = false;

            while (r >= 0 && r < SIZE && c >= 0 && c < SIZE) {
                if (board[r][c] == opponentPiece) {
                    hasOpponentPiece = true;
                } else if (board[r][c] == currentPlayer && hasOpponentPiece) {
                    valid = true;
                    break;
                } else {
                    break;
                }
                r += dRow;
                c += dCol;
            }
        }
    }

    return valid;
}

void place_piece(int row, int col, char currentPlayer) {
    board[row][col] = currentPlayer;

    for (int dRow = -1; dRow <= 1; dRow++) {
        for (int dCol = -1; dCol <= 1; dCol++) {
            if (dRow == 0 && dCol == 0) continue;

            int r = row + dRow, c = col + dCol;
            bool hasOpponentPiece = false;

            while (r >= 0 && r < SIZE && c >= 0 && c < SIZE) {
                if (board[r][c] == opponent) {
                    hasOpponentPiece = true;
                } else if (board[r][c] == currentPlayer && hasOpponentPiece) {
                    while (r != row || c != col) {
                        r -= dRow;
                        c -= dCol;
                        board[r][c] = currentPlayer;
                    }
                    break;
                } else {
                    break;
                }
                r += dRow;
                c += dCol;
            }
        }
    }
}

bool has_valid_moves(char currentPlayer) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (is_valid_move(i, j, currentPlayer)) {
                return true;
            }
        }
    }
    return false;
}

void ai_move() {
    int bestRow = -1, bestCol = -1;
    int bestScore = -1000;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (is_valid_move(i, j, opponent)) {
                char temp_board[SIZE][SIZE];
                memcpy(temp_board, board, sizeof(temp_board));

                place_piece(i, j, opponent);
                int score = evaluate_board(temp_board);
                
                if (score > bestScore) {
                    bestScore = score;
                    bestRow = i;
                    bestCol = j;
                }

                memcpy(board, temp_board, sizeof(temp_board));
            }
        }
    }
    if (bestRow != -1 && bestCol != -1) {
        place_piece(bestRow, bestCol, opponent);
    }
}

int evaluate_board(char temp_board[SIZE][SIZE]) {
    int score = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (temp_board[i][j] == opponent) {
                score++;
            } else if (temp_board[i][j] == player) {
                score--;
            }
        }
    }
    return score;
}

void play_game() {
    initialize_board();
    while (true) {
        print_board();
        if (has_valid_moves(player)) {
            int row, col;
            char colChar;
            printf("Your move (e.g. 'a3'): ");
            scanf(" %c%d", &colChar, &row);
            col = colChar - 'a';
            row -= 1; // convert to zero-indexing

            if (is_valid_move(row, col, player)) {
                place_piece(row, col, player);
            } else {
                printf("Invalid move, try again.\n");
                continue;
            }
        } else {
            printf("No valid moves for you. Skipping...\n");
        }

        if (has_valid_moves(opponent)) {
            ai_move();
        } else {
            printf("AI has no valid moves. You win this round!\n");
        }
    }
}

int main() {
    play_game();
    return 0;
}