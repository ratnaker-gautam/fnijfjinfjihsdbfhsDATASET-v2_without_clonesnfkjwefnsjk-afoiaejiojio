//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2 } Piece;
typedef struct {
    Piece board[SIZE][SIZE];
} Game;

// Function prototypes
void initializeGame(Game *game);
void printBoard(const Game *game);
int movePiece(Game *game, int startX, int startY, int endX, int endY);
int isValidMove(const Game *game, int startX, int startY, int endX, int endY, Piece player);
int switchPlayer(Piece player);
void playGame();

int main() {
    printf("Welcome to the Cheerful Checkers Game!\n");
    playGame();
    return 0;
}

void initializeGame(Game *game) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (row < 3 && (row + col) % 2 != 0) {
                game->board[row][col] = PLAYER1;
            } else if (row > 4 && (row + col) % 2 != 0) {
                game->board[row][col] = PLAYER2;
            } else {
                game->board[row][col] = EMPTY;
            }
        }
    }
}

void printBoard(const Game *game) {
    printf("  a b c d e f g h\n");
    printf(" -----------------\n");
    for (int row = SIZE - 1; row >= 0; row--) {
        printf("%d|", row + 1);
        for (int col = 0; col < SIZE; col++) {
            switch (game->board[row][col]) {
                case EMPTY: printf(". "); break;
                case PLAYER1: printf("X "); break;
                case PLAYER2: printf("O "); break;
            }
        }
        printf("|\n");
    }
    printf(" -----------------\n");
}

int movePiece(Game *game, int startX, int startY, int endX, int endY) {
    Piece player = game->board[startX][startY];
    if (isValidMove(game, startX, startY, endX, endY, player)) {
        game->board[endX][endY] = player;
        game->board[startX][startY] = EMPTY;
        return 1;
    }
    return 0;
}

int isValidMove(const Game *game, int startX, int startY, int endX, int endY, Piece player) {
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE)
        return 0;

    if (game->board[endX][endY] != EMPTY)
        return 0;

    int direction = (player == PLAYER1) ? 1 : -1;
    if (endX == startX + direction && (endY == startY - 1 || endY == startY + 1))
        return 1;

    // Check for jump move
    int jumpX = startX + direction * 2;
    int jumpY = startY + (endY > startY ? 2 : -2);
    if (jumpX >= 0 && jumpX < SIZE && jumpY >= 0 && jumpY < SIZE) {
        if (game->board[jumpX][jumpY] == EMPTY && 
            game->board[startX + direction][startY + (endY > startY ? 1 : -1)] != EMPTY &&
            game->board[startX + direction][startY + (endY > startY ? 1 : -1)] != player) 
        {
            return 1;
        }
    }
    return 0;
}

int switchPlayer(Piece player) {
    return (player == PLAYER1) ? PLAYER2 : PLAYER1;
}

void playGame() {
    Game game;
    initializeGame(&game);
    Piece currentPlayer = PLAYER1;
    char input[10];

    while (1) {
        printBoard(&game);
        printf("Player %d's Turn! Enter your move (e.g., 'b2 c3') or 'q' to quit: ", currentPlayer == PLAYER1 ? 1 : 2);
        fgets(input, sizeof(input), stdin);
        if (input[0] == 'q') break;

        char fromCol, toCol;
        int fromRow, toRow;
        sscanf(input, "%c%d %c%d", &fromCol, &fromRow, &toCol, &toRow);

        int startX = fromRow - 1;
        int startY = fromCol - 'a';
        int endX = toRow - 1;
        int endY = toCol - 'a';

        if (movePiece(&game, startX, startY, endX, endY)) {
            printf("Move made!\n");
            currentPlayer = switchPlayer(currentPlayer);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    printf("Thanks for playing the Cheerful Checkers Game! Bye!\n");
}