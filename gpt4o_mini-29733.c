//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Player;

typedef struct {
    PieceType type;
    Player player;
} Piece;

Piece board[SIZE][SIZE];

void initialize_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j].type = EMPTY;
            board[i][j].player = WHITE; // Default player
        }
    }
    // Initialize pieces...
    for (int j = 0; j < SIZE; j++) {
        board[1][j].type = PAWN;    // White pawns
        board[6][j].type = PAWN;    // Black pawns
    }
    board[0][0].type = board[0][7].type = ROOK;    // White rooks
    board[0][1].type = board[0][6].type = KNIGHT;  // White knights
    board[0][2].type = board[0][5].type = BISHOP;  // White bishops
    board[0][3].type = QUEEN;   // White queen
    board[0][4].type = KING;     // White king

    board[7][0].type = board[7][7].type = ROOK;    // Black rooks
    board[7][1].type = board[7][6].type = KNIGHT;  // Black knights
    board[7][2].type = board[7][5].type = BISHOP;  // Black bishops
    board[7][3].type = QUEEN;   // Black queen
    board[7][4].type = KING;     // Black king
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            switch (board[i][j].type) {
                case EMPTY: printf(". "); break;
                case PAWN: printf("%c ", board[i][j].player == WHITE ? 'P' : 'p'); break;
                case ROOK: printf("%c ", board[i][j].player == WHITE ? 'R' : 'r'); break;
                case KNIGHT: printf("%c ", board[i][j].player == WHITE ? 'N' : 'n'); break;
                case BISHOP: printf("%c ", board[i][j].player == WHITE ? 'B' : 'b'); break;
                case QUEEN: printf("%c ", board[i][j].player == WHITE ? 'Q' : 'q'); break;
                case KING: printf("%c ", board[i][j].player == WHITE ? 'K' : 'k'); break;
            }
        }
        printf("%d\n", SIZE - i);
    }
    printf(" a b c d e f g h\n");
}

int is_valid_move(int startX, int startY, int endX, int endY) {
    // Add simple rules for validating moves.
    if (endX < 0 || endY < 0 || endX >= SIZE || endY >= SIZE) {
        return 0; // Out of bounds
    }
    if (board[endX][endY].type != EMPTY 
        && board[endX][endY].player == board[startX][startY].player) {
        return 0; // Can't capture own piece
    }
    // For simplicity, allow any move.
    return 1;
}

void make_move(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY].type = EMPTY;
}

void ai_move() {
    int startX, startY, endX, endY;
    while (1) {
        startX = rand() % SIZE;
        startY = rand() % SIZE;
        endX = rand() % SIZE;
        endY = rand() % SIZE;

        if (board[startX][startY].player == BLACK 
            && is_valid_move(startX, startY, endX, endY)) {
            make_move(startX, startY, endX, endY);
            break;
        }
    }
}

int main() {
    initialize_board();
    print_board();
    Player currentPlayer = WHITE;

    while (1) {
        if (currentPlayer == WHITE) {
            int startX, startY, endX, endY;
            printf("Enter your move (startX startY endX endY): ");
            scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
            if (is_valid_move(startX, startY, endX, endY)) {
                make_move(startX, startY, endX, endY);
                currentPlayer = BLACK;
            } else {
                printf("Invalid move!\n");
            }
        } else {
            ai_move();
            currentPlayer = WHITE;
        }
        print_board();
    }

    return 0;
}