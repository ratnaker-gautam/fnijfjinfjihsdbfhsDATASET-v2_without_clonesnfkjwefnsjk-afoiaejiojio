//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } Piece;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    Piece piece;
    Color color;
} Square;

Square board[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].piece = EMPTY;
        }
    }

    // Initialize pawns
    for (int j = 0; j < BOARD_SIZE; j++) {
        board[1][j].piece = PAWN;
        board[1][j].color = WHITE;
        board[6][j].piece = PAWN;
        board[6][j].color = BLACK;
    }

    // Initialize rooks
    board[0][0].piece = ROOK; board[0][0].color = WHITE;
    board[0][7].piece = ROOK; board[0][7].color = WHITE;
    board[7][0].piece = ROOK; board[7][0].color = BLACK;
    board[7][7].piece = ROOK; board[7][7].color = BLACK;

    // Initialize knights
    board[0][1].piece = KNIGHT; board[0][1].color = WHITE;
    board[0][6].piece = KNIGHT; board[0][6].color = WHITE;
    board[7][1].piece = KNIGHT; board[7][1].color = BLACK;
    board[7][6].piece = KNIGHT; board[7][6].color = BLACK;

    // Initialize bishops
    board[0][2].piece = BISHOP; board[0][2].color = WHITE;
    board[0][5].piece = BISHOP; board[0][5].color = WHITE;
    board[7][2].piece = BISHOP; board[7][2].color = BLACK;
    board[7][5].piece = BISHOP; board[7][5].color = BLACK;

    // Initialize queens
    board[0][3].piece = QUEEN; board[0][3].color = WHITE;
    board[7][3].piece = QUEEN; board[7][3].color = BLACK;

    // Initialize kings
    board[0][4].piece = KING; board[0][4].color = WHITE;
    board[7][4].piece = KING; board[7][4].color = BLACK;
}

void printBoard() {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j].piece) {
                case PAWN:   printf("P "); break;
                case KNIGHT: printf("N "); break;
                case BISHOP: printf("B "); break;
                case ROOK:   printf("R "); break;
                case QUEEN:  printf("Q "); break;
                case KING:   printf("K "); break;
                case EMPTY:  printf(". "); break;
            }
        }
        printf("%d\n", 8 - i);
    }
    printf("  a b c d e f g h\n\n");
}

int isMoveValid(int startX, int startY, int endX, int endY) {
    // Simple validation: Ensure the destination is within bounds
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0;
    }
    // If the destination square is occupied by the same color
    if (board[endX][endY].piece != EMPTY && board[endX][endY].color == board[startX][startY].color) {
        return 0;
    }
    return 1; // Move is valid, additional rules can be applied
}

void makeMove(int startX, int startY, int endX, int endY) {
    if (isMoveValid(startX, startY, endX, endY)) {
        board[endX][endY] = board[startX][startY];
        board[startX][startY].piece = EMPTY;
    } else {
        printf("Invalid move!\n");
    }
}

void playGame() {
    char input[5];
    int startX, startY, endX, endY;
    Color currentTurn = WHITE;

    while (1) {
        printBoard();
        printf("Player %s, enter your move (e.g., e2 e4): ", currentTurn == WHITE ? "White" : "Black");
        fgets(input, sizeof(input), stdin);
        
        // Convert input into usable coordinates
        startY = input[0] - 'a';
        startX = 8 - (input[1] - '0');
        endY = input[3] - 'a';
        endX = 8 - (input[4] - '0');

        makeMove(startX, startY, endX, endY);
        
        // Switch player
        currentTurn = (currentTurn == WHITE) ? BLACK : WHITE;
    }
}

int main() {
    initializeBoard();
    playGame();
    return 0;
}