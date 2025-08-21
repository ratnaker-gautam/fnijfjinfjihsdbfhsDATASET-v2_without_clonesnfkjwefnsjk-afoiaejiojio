//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

char board[SIZE][SIZE];

void init_board() {
    char initial[SIZE][SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    memcpy(board, initial, sizeof(initial));
}

void print_board() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int x1, int y1, int x2, int y2) {
    if (x2 < 0 || x2 >= SIZE || y2 < 0 || y2 >= SIZE) return 0; // Out of bounds
    if (board[x1][y1] == ' ') return 0; // No piece to move
    if (board[x2][y2] != ' ' && ((board[x1][y1] >= 'a' && board[x2][y2] >= 'a') || (board[x1][y1] <= 'Z' && board[x2][y2] <= 'Z'))) return 0; // Cannot capture own piece
    return 1; // Move is valid
}

void move_piece(char *from, char *to) {
    int x1 = 8 - (from[1] - '0'), y1 = from[0] - 'a';
    int x2 = 8 - (to[1] - '0'), y2 = to[0] - 'a';
    
    if (is_valid_move(x1, y1, x2, y2)) {
        board[x2][y2] = board[x1][y1];
        board[x1][y1] = ' ';
    } else {
        printf("Invalid move from %s to %s\n", from, to);
    }
}

int main() {
    char from[3], to[3];
    init_board();
    while (1) {
        print_board();
        printf("Enter your move (e.g. e2 e4): ");
        scanf("%s %s", from, to);
        move_piece(from, to);
        printf("\n");
    }
    return 0;
}