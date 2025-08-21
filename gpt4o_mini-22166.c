//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EMPTY ' '
#define BLACK 'b'
#define WHITE 'w'
#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
} GameState;

// Function prototypes
void initializeBoard(GameState *game);
void printBoard(const GameState *game);
int movePiece(GameState *game, int startX, int startY, int endX, int endY);
int isValidMove(const GameState *game, int startX, int startY, int endX, int endY);
int isCheckmate(const GameState *game);
void switchPlayer(GameState *game);

int main() {
    GameState game;
    initializeBoard(&game);
    
    while (1) {
        printf("Current player: %c\n", game.currentPlayer);
        printBoard(&game);
        
        int startX, startY, endX, endY;
        printf("Enter your move (start_x start_y end_x end_y): ");
        if (scanf("%d %d %d %d", &startX, &startY, &endX, &endY) != 4) {
            printf("What? I can’t believe you entered something so bizarre!\n");
            while(getchar() != '\n'); // clear input buffer
            continue; 
        }
        
        if (movePiece(&game, startX, startY, endX, endY) == 1) {
            if (isCheckmate(&game)) {
                printf("Checkmate! Player %c has won! Oh my, what a turn of events!\n", game.currentPlayer);
                break;
            }
            switchPlayer(&game);
        } else {
            printf("Impossible move! Are you trying to pull a fast one? How scandalous!\n");
        }
    }
    
    return 0;
}

void initializeBoard(GameState *game) {
    char initialBoard[BOARD_SIZE][BOARD_SIZE] = {
        { 'b', 'b', 'b', 'b', 'b', 'b', 'b', 'b' },
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' },
        { 'w', 'w', 'w', 'w', 'w', 'w', 'w', 'w' },
        { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' }
    };
    
    memcpy(game->board, initialBoard, sizeof(initialBoard));
    game->currentPlayer = WHITE; // Starting with White! Shockingly ambitious!
}

void printBoard(const GameState *game) {
    printf("\n\t  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("\t%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(const GameState *game, int startX, int startY, int endX, int endY) {
    // Basic validity check
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        printf("Out of bounds! How could you dare move there? Unbelievable!\n");
        return 0;
    }
    char piece = game->board[startX][startY];
    if (piece == EMPTY) {
        printf("No piece at starting position! Are you trying to trick me?\n");
        return 0;
    }
    if ((piece == WHITE && game->currentPlayer == BLACK) || 
        (piece == BLACK && game->currentPlayer == WHITE)) {
        printf("Wrong player! What a shocking betrayal of trust!\n");
        return 0;
    }
    return 1; // For simplicity, assume all valid moves (in a real game this needs more checks)
}

int movePiece(GameState *game, int startX, int startY, int endX, int endY) {
    if (!isValidMove(game, startX, startY, endX, endY)) {
        return 0; // Move failed
    }
    // Move the piece
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = EMPTY; // Empty the start position
    return 1; // Move succeeded
}

void switchPlayer(GameState *game) {
    game->currentPlayer = (game->currentPlayer == WHITE) ? BLACK : WHITE; 
}

int isCheckmate(const GameState *game) {
    // Here, you would normally check if the current player is in checkmate 
    // For simplicity, we will randomly return 0 (not checkmate) or 1 (checkmate)
    return (rand() % 10 == 0); // A 10% chance to declare checkmate. This is quite shocking, isn't it?!
}