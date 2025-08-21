//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 8
#define WHITE 'W'
#define BLACK 'B'
#define EMPTY '.'

char board[SIZE][SIZE];
char turn;

void initialize_board() {
    memset(board, EMPTY, sizeof(board));
    for (int i = 0; i < SIZE; i++) {
        board[1][i] = WHITE;  // white pawns
        board[6][i] = BLACK;  // black pawns
    }
    board[0][0] = board[0][7] = WHITE;  // white rooks
    board[0][1] = board[0][6] = WHITE;  // white knights
    board[0][2] = board[0][5] = WHITE;  // white bishops
    board[0][3] = WHITE;  // white queen
    board[0][4] = WHITE;  // white king
    
    board[7][0] = board[7][7] = BLACK;  // black rooks
    board[7][1] = board[7][6] = BLACK;  // black knights
    board[7][2] = board[7][5] = BLACK;  // black bishops
    board[7][3] = BLACK;  // black queen
    board[7][4] = BLACK;  // black king
}

void print_board() {
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

bool is_valid_move(int sx, int sy, int dx, int dy) {
    // Implement specific piece move validations here
    char piece = board[sx][sy];
    if (piece == EMPTY) return false;
    if ((piece == WHITE && turn != WHITE) || (piece == BLACK && turn != BLACK)) return false;
    // Simplified for demonstration; additional rules should be implemented based on pieces
    return true;
}

void make_move(int sx, int sy, int dx, int dy) {
    board[dx][dy] = board[sx][sy];
    board[sx][sy] = EMPTY;
}

void switch_turn() {
    turn = (turn == WHITE) ? BLACK : WHITE;
}

void ai_move() {
    srand(time(NULL));
    int sx, sy, dx, dy;
    do {
        sx = rand() % SIZE;
        sy = rand() % SIZE;
        dx = rand() % SIZE;
        dy = rand() % SIZE;
    } while (!is_valid_move(sx, sy, dx, dy));
    make_move(sx, sy, dx, dy);
    printf("AI moved from %c%d to %c%d\n", sy + 'a', sx + 1, dy + 'a', dx + 1);
}

void play_game() {
    turn = WHITE;  // Start with White
    while (true) {
        print_board();
        if (turn == WHITE) {
            int srcX, srcY, destX, destY;
            char srcCol, destCol;
            printf("White's turn (enter move: e2 e4): ");
            scanf(" %c%d %c%d", &srcCol, &srcX, &destCol, &destY);
            srcX--; destY--; srcY = srcCol - 'a'; destX = destCol - 'a';
            if (is_valid_move(srcX, srcY, destX, destY)) {
                make_move(srcX, srcY, destX, destY);
                switch_turn();
            } else {
                printf("Invalid move, try again.\n");
            }
        } else {
            ai_move();
            switch_turn();
        }
    }
}

int main() {
    initialize_board();
    printf("Welcome to Cryptic Chess AI!\n");
    play_game();
    return 0;
}