//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define BOARD_SIZE 8
#define MAX_MOVES 64

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    bool whiteToMove;
} GameState;

typedef struct {
    int x, y;
} Move;

void initBoard(GameState *state) {
    const char *initialSetup[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "--------",
        "--------",
        "--------",
        "--------",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(state->board[i], initialSetup[i]);
    }
    state->whiteToMove = true;
}

void displayBoard(const GameState *state) {
    printf("\n  a b c d e f g h\n");
    printf(" +-----------------\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d| ", 8 - row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%c ", state->board[row][col]);
        }
        printf("|\n");
    }
    printf(" +-----------------\n");
}

bool isValidMove(const GameState *state, Move move) {
    if (move.x < 0 || move.x >= BOARD_SIZE || 
        move.y < 0 || move.y >= BOARD_SIZE) {
        return false;
    }
    char piece = state->board[move.y][move.x];
    if (state->whiteToMove && (piece < 'A' || piece > 'Z')) {
        return false; // Not a white piece
    }
    if (!state->whiteToMove && (piece < 'a' || piece > 'z')) {
        return false; // Not a black piece
    }
    return true;
}

void makeMove(GameState *state, Move move) {
    char piece = state->board[move.y][move.x];
    state->board[move.y][move.x] = '-';
    state->board[move.y][move.x] = piece;
    state->whiteToMove = !state->whiteToMove;
}

void generateMoves(GameState *state, Move moves[], int *numMoves) {
    *numMoves = 0;
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            if (isValidMove(state, (Move){x, y})) {
                moves[(*numMoves)++] = (Move){x, y};
            }
        }
    }
}

void playGame() {
    GameState state;
    initBoard(&state);
    Move moves[MAX_MOVES];
    int numMoves;

    while (true) {
        displayBoard(&state);
        printf("\n%s's Turn\n", state.whiteToMove ? "White" : "Black");
        generateMoves(&state, moves, &numMoves);

        if (numMoves == 0) {
            printf("No valid moves available. Game Over.\n");
            break;
        }

        int chosenMove = rand() % numMoves;
        makeMove(&state, moves[chosenMove]);

        printf("Move chosen: %d,%d\n", moves[chosenMove].x, moves[chosenMove].y);
    }
}

int main() {
    srand(time(NULL)); // Seed for random choice in moves
    playGame();
    return 0;
}