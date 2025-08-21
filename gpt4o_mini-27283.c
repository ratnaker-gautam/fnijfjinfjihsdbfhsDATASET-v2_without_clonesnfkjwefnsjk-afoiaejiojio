//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#define BOARD_SIZE 8

// Define the pieces
typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } Piece;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    Piece piece;
    Color color;
} Square;

Square board[BOARD_SIZE][BOARD_SIZE];

void init_board() {
    // Initialize empty squares
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].piece = EMPTY;
        }
    }
    
    // Setup pieces for both sides
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i].piece = PAWN;
        board[1][i].color = WHITE;
        board[6][i].piece = PAWN;
        board[6][i].color = BLACK;
    }
    
    // Rooks
    board[0][0].piece = ROOK; board[0][0].color = WHITE;
    board[0][7].piece = ROOK; board[0][7].color = WHITE;
    board[7][0].piece = ROOK; board[7][0].color = BLACK;
    board[7][7].piece = ROOK; board[7][7].color = BLACK;
    
    // Knights
    board[0][1].piece = KNIGHT; board[0][1].color = WHITE;
    board[0][6].piece = KNIGHT; board[0][6].color = WHITE;
    board[7][1].piece = KNIGHT; board[7][1].color = BLACK;
    board[7][6].piece = KNIGHT; board[7][6].color = BLACK;
    
    // Bishops
    board[0][2].piece = BISHOP; board[0][2].color = WHITE;
    board[0][5].piece = BISHOP; board[0][5].color = WHITE;
    board[7][2].piece = BISHOP; board[7][2].color = BLACK;
    board[7][5].piece = BISHOP; board[7][5].color = BLACK;
    
    // Queens and Kings
    board[0][3].piece = QUEEN; board[0][3].color = WHITE;
    board[0][4].piece = KING; board[0][4].color = WHITE;
    board[7][3].piece = QUEEN; board[7][3].color = BLACK;
    board[7][4].piece = KING; board[7][4].color = BLACK;
}

void display_board() {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j].piece) {
                case PAWN: printf("P"); break;
                case ROOK: printf("R"); break;
                case KNIGHT: printf("N"); break;
                case BISHOP: printf("B"); break;
                case QUEEN: printf("Q"); break;
                case KING: printf("K"); break;
                default: printf("."); break;
            }
            printf(" ");
        }
        printf("%d\n", 8 - i);
    }
    printf("  a b c d e f g h\n");
}

bool is_valid_move(int start_x, int start_y, int end_x, int end_y) {
    // Validate range
    if (start_x < 0 || start_x >= BOARD_SIZE || start_y < 0 || start_y >= BOARD_SIZE ||
        end_x < 0 || end_x >= BOARD_SIZE || end_y < 0 || end_y >= BOARD_SIZE) {
        return false;
    }

    // Get piece
    Square from_square = board[start_x][start_y];
    Square to_square = board[end_x][end_y];

    // Don't allow moving out of turn
    if (to_square.color == from_square.color) {
        return false;
    }
    
    // Placeholder logic (no real movement validation, just basic rules)
    if (from_square.piece != EMPTY) {
        return true;
    }
    return false;
}

void move_piece(int start_x, int start_y, int end_x, int end_y) {
    if (is_valid_move(start_x, start_y, end_x, end_y)) {
        board[end_x][end_y] = board[start_x][start_y];
        board[start_x][start_y].piece = EMPTY;
        board[start_x][start_y].color = WHITE; // Reset color of empty square
    }
}

int main() {
    init_board();
    display_board();

    char command[5];
    while (true) {
        printf("Enter move (e.g., e2 e4): ");
        fgets(command, sizeof(command), stdin);

        int start_x = 8 - (command[1] - '0');
        int start_y = command[0] - 'a';
        int end_x = 8 - (command[4] - '0');
        int end_y = command[3] - 'a';

        move_piece(start_x, start_y, end_x, end_y);
        display_board();
    }
    
    return 0;
}