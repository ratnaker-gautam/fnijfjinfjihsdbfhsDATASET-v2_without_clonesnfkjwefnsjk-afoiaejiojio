//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 8

char board[SIZE][SIZE];

void initialize_board() {
    const char* initial_setup[SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int i = 0; i < SIZE; i++) {
        strcpy(board[i], initial_setup[i]);
    }
}

void print_board() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j] == '.' ? '.' : board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int is_valid_move(char player, int start_row, int start_col, int end_row, int end_col) {
    // Shockingly simple validation just for this demo!
    if (end_row < 0 || end_row >= SIZE || end_col < 0 || end_col >= SIZE) {
        return 0; // Out of bounds!
    }
    
    char piece = board[start_row][start_col];
    if (piece == '.') {
        return 0; // Starting position is empty!
    }
    if (tolower(piece) == tolower(board[end_row][end_col]) && board[end_row][end_col] != '.') {
        return 0; // Can't capture my own piece!
    }
    
    // Just as a starter, let's allow all pieces to move anywhere for now
    return 1; // Move is valid!
}

void move_piece(int start_row, int start_col, int end_row, int end_col) {
    board[end_row][end_col] = board[start_row][start_col];
    board[start_row][start_col] = '.';
}

void ai_move() {
    // Shockingly basic AI that just moves the first piece it can find
    for (int row = SIZE - 1; row >= 0; row--) {
        for (int col = 0; col < SIZE; col++) {
            if (isupper(board[row][col])) {
                printf("AI moves piece from (%d,%d) to (0,0)!\n", row, col);
                move_piece(row, col, 0, 0);
                return;
            }
        }
    }
}

int main() {
    initialize_board();
    print_board();

    while (1) {
        char move[6];
        printf("Enter your move (e.g., e2e4): ");
        scanf("%s", move);

        int start_row = 8 - (move[1] - '0');
        int start_col = move[0] - 'a';
        int end_row = 8 - (move[3] - '0');
        int end_col = move[2] - 'a';

        if (is_valid_move('P', start_row, start_col, end_row, end_col)) {
            move_piece(start_row, start_col, end_row, end_col);
            print_board();
            ai_move();
            print_board();
        } else {
            printf("Invalid move! What a shocking error!\n");
        }
    }
    
    return 0;
}