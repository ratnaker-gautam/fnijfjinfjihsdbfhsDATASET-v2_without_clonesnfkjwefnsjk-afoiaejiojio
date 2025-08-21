//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE_PAWN 'P'
#define BLACK_PAWN 'p'
#define WHITE_KING 'K'
#define BLACK_KING 'k'

char board[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
    memset(board, EMPTY, sizeof(board));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i] = WHITE_PAWN;
        board[6][i] = BLACK_PAWN;
    }
    board[0][4] = WHITE_KING;
    board[7][4] = BLACK_KING;
}

void print_board() {
    printf("  a b c d e f g h\n");
    printf(" +----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int start_x, int start_y, int end_x, int end_y) {
    // Currently a very basic rule validation
    if (end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE) 
        return 0;
    if (board[end_x][end_y] != EMPTY && 
        ((board[start_x][start_y] == WHITE_PAWN && board[end_x][end_y] == WHITE_PAWN) || 
         (board[start_x][start_y] == BLACK_PAWN && board[end_x][end_y] == BLACK_PAWN))) 
        return 0;
    
    return 1;
}

void make_move(int start_x, int start_y, int end_x, int end_y) {
    board[end_x][end_y] = board[start_x][start_y];
    board[start_x][start_y] = EMPTY;
}

void simple_ai_move() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == BLACK_PAWN) {
                int target_x = i + 1;
                if (is_valid_move(i, j, target_x, j)) {
                    make_move(i, j, target_x, j);
                    return;
                }
            }
        }
    }
}

void play_game() {
    char input[5];
    while (1) {
        print_board();
        
        // Player's move
        printf("Enter your move (e.g., e2 e4): ");
        fgets(input, sizeof(input), stdin);
        int start_x = BOARD_SIZE - (input[1] - '0');
        int start_y = input[0] - 'a';
        int end_x = BOARD_SIZE - (input[4] - '0');
        int end_y = input[3] - 'a';

        if (is_valid_move(start_x, start_y, end_x, end_y)) {
            make_move(start_x, start_y, end_x, end_y);
            simple_ai_move();
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
}

int main() {
    initialize_board();
    play_game();
    return 0;
}