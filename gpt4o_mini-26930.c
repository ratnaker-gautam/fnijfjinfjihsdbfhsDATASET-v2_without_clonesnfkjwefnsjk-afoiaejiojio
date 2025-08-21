//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

// Piece symbols
#define EMPTY ' '
#define PAWN 'P'
#define ROOK 'R'
#define KNIGHT 'N'
#define BISHOP 'B'
#define QUEEN 'Q'
#define KING 'K'

// Chess board structure
char board[BOARD_SIZE][BOARD_SIZE];

// Function prototypes
void initializeBoard();
void printBoard();
int isValidMove(int startX, int startY, int endX, int endY);
void movePiece(int startX, int startY, int endX, int endY);
void aiMove();
int isGameOver();
void getInputAndMove();
void displayInstructions();

int main() {
    srand(time(NULL)); // Seed for random moves
    initializeBoard();
    displayInstructions();

    while (!isGameOver()) {
        printBoard();
        getInputAndMove();
        if (isGameOver()) break;
        aiMove();
    }

    printf("Game Over!\n");
    return 0;
}

void initializeBoard() {
    const char *initialBoard[BOARD_SIZE] = {
        "RNBQKBNR",
        "PPPPPPPP",
        "        ",
        "        ",
        "        ",
        "        ",
        "pppppppp",
        "rnbqkbnr"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = initialBoard[i][j];
        }
    }
}

void printBoard() {
    printf("\n  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void displayInstructions() {
    printf("Instructions:\n");
    printf("Input moves in the format 'A2 A3' (from-to)\n");
    printf("Example: move from A2 to A3 -> type 'A2 A3'\n");
    printf("Type 'exit' to quit the game.\n");
}

int isValidMove(int startX, int startY, int endX, int endY) {
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) return 0;
    if (board[startX][startY] == EMPTY) return 0; // Starting position must have a piece

    // For simplicity, any move of non-empty pieces is treated as valid
    // Unit tests could expand this to check specific piece rules
    return 1;
}

void movePiece(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = EMPTY;
}

void aiMove() {
    int startX, startY, endX, endY, validMove;
    do {
        startX = rand() % BOARD_SIZE;
        startY = rand() % BOARD_SIZE;
        endX = rand() % BOARD_SIZE;
        endY = rand() % BOARD_SIZE;
        validMove = isValidMove(startX, startY, endX, endY);
    } while (!validMove);

    printf("AI moves from %d %d to %d %d\n", startX, startY, endX, endY);
    movePiece(startX, startY, endX, endY);
}

int isGameOver() {
    // Check for a specific victory condition or draw condition here
    return 0; // Modifiable based on game logic
}

void getInputAndMove() {
    char input[10];
    int startX, startY, endX, endY;

    printf("Your move: ");
    fgets(input, sizeof(input), stdin);

    if (strcmp(input, "exit\n") == 0) {
        exit(0);
    }

    sscanf(input, "%c%d %c%d", &startX, &startY, &endX, &endY);
    
    startX = BOARD_SIZE - startY; // Convert user coordinates
    startY = startX - 'A';
    endX = BOARD_SIZE - endY; // Convert user coordinates
    endY = endX - 'A';

    if (isValidMove(startX, startY, endX, endY)) {
        movePiece(startX, startY, endX, endY);
    } else {
        printf("Invalid move!\n");
    }
}