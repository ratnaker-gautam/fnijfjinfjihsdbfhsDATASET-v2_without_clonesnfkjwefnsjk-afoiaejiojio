//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

#define BOARD_SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY '.'

char board[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
    // Placing pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i] = WHITE;
        board[6][i] = BLACK;
    }

    // Placing other pieces
    board[0][0] = board[0][7] = 'R'; // Rooks
    board[0][1] = board[0][6] = 'N'; // Knights
    board[0][2] = board[0][5] = 'B'; // Bishops
    board[0][3] = 'Q'; // Queen
    board[0][4] = 'K'; // King

    board[7][0] = board[7][7] = 'r'; // Rooks
    board[7][1] = board[7][6] = 'n'; // Knights
    board[7][2] = board[7][5] = 'b'; // Bishops
    board[7][3] = 'q'; // Queen
    board[7][4] = 'k'; // King
}

void print_board() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_move(int start_x, int start_y, int end_x, int end_y, char color) {
    if (end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE) return false;
    if (board[end_x][end_y] != EMPTY && (board[end_x][end_y] == color || board[end_x][end_y] == color + 32)) return false;
    return true;
}

void make_move(int start_x, int start_y, int end_x, int end_y) {
    board[end_x][end_y] = board[start_x][start_y];
    board[start_x][start_y] = EMPTY;
}

void play_turn(char color) {
    char input[5];
    printf("%c to play. Enter move (e.g., e2 e4): ", color);
    fgets(input, sizeof(input), stdin);
    
    // Parse input
    int start_x = 8 - (input[1] - '0');
    int start_y = input[0] - 'a';
    int end_x = 8 - (input[4] - '0');
    int end_y = input[3] - 'a';

    if (is_valid_move(start_x, start_y, end_x, end_y, color)) {
        make_move(start_x, start_y, end_x, end_y);
    } else {
        printf("Invalid move. Try again.\n");
        play_turn(color);
    }
}

bool check_for_winner() {
    bool white_king = false, black_king = false;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 'K') white_king = true;
            if (board[i][j] == 'k') black_king = true;
        }
    }
    if (!white_king) {
        printf("Black wins!\n");
        return true;
    }
    if (!black_king) {
        printf("White wins!\n");
        return true;
    }
    return false;
}

int main() {
    initialize_board();
    char current_turn = WHITE;
    while (true) {
        print_board();
        play_turn(current_turn);
        if (check_for_winner()) {
            break;
        }
        current_turn = (current_turn == WHITE) ? BLACK : WHITE;
        sleep(1);
    }
    return 0;
}