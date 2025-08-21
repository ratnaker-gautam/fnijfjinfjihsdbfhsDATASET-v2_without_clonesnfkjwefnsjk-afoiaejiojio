//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

char board[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
    memset(board, EMPTY, sizeof(board));
    // Place pieces for White
    board[0][0] = board[0][7] = WHITE;  // Rooks
    board[0][1] = board[0][6] = WHITE;  // Knights
    board[0][2] = board[0][5] = WHITE;  // Bishops
    board[0][3] = WHITE;                 // Queen
    board[0][4] = WHITE;                 // King
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i] = WHITE;  // Pawns
    }
    // Place pieces for Black
    board[7][0] = board[7][7] = BLACK;  // Rooks
    board[7][1] = board[7][6] = BLACK;  // Knights
    board[7][2] = board[7][5] = BLACK;  // Bishops
    board[7][3] = BLACK;                 // Queen
    board[7][4] = BLACK;                 // King
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[6][i] = BLACK;  // Pawns
    }
}

void print_board() {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int start_x, int start_y, int end_x, int end_y, char player) {
    // Check if the move is within bounds
    if (start_x < 0 || start_x >= BOARD_SIZE || start_y < 0 || start_y >= BOARD_SIZE ||
        end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE) {
        return 0;
    }
    // Check if the start square is occupied by player's piece
    if (board[start_x][start_y] != player) {
        return 0;
    }
    // Check for empty destination or capturing opponent's piece
    if (board[end_x][end_y] != EMPTY && board[end_x][end_y] == player) {
        return 0;
    }
    return 1; // Valid move
}

void make_move(int start_x, int start_y, int end_x, int end_y) {
    board[end_x][end_y] = board[start_x][start_y];
    board[start_x][start_y] = EMPTY;
}

void ai_move() {
    // For simplicity, AI will just move a pawn forward if possible
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[1][j] == WHITE) { // Check for White pawns
            if (board[2][j] == EMPTY) {
                make_move(1, j, 2, j);
                return;
            }
        }
    }
}

void player_move() {
    char input[5];
    int start_x, start_y, end_x, end_y;
    printf("Enter your move (e.g., e2 e4): ");
    fgets(input, sizeof(input), stdin);
    sscanf(input, "%c%d %c%d", &input[0], &start_x, &input[2], &end_x);
    start_y = input[0] - 'a';
    end_y = input[2] - 'a';
    start_x = 8 - start_x; // Convert to 0-based index
    end_x = 8 - end_x;

    if (is_valid_move(start_x, start_y, end_x, end_y, WHITE)) {
        make_move(start_x, start_y, end_x, end_y);
    } else {
        printf("Invalid move. Try again.\n");
        player_move();
    }
}

int main() {
    printf("Welcome to Chess AI\n");
    initialize_board();
    while (1) {
        print_board();
        player_move();
        print_board();
        ai_move();
    }
    return 0;
}