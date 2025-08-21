//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define BOARD_SIZE 10
#define NUM_MINES 10

// Data structures
typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    Position position;
    int value;
    int revealed;
} Tile;

// Function prototypes
void initializeBoard(Tile board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(Tile board[BOARD_SIZE][BOARD_SIZE]);
int countMinesAround(Tile board[BOARD_SIZE][BOARD_SIZE], int row, int col);
int playGame(Tile board[BOARD_SIZE][BOARD_SIZE]);

// Main function
int main() {
    // Initialize the board
    Tile board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);

    // Print the board
    printBoard(board);

    // Play the game
    int result = playGame(board);

    // Print the result
    if (result == 1) {
        printf("You win!\n");
    } else {
        printf("You lose!\n");
    }

    return 0;
}

// Function definitions
void initializeBoard(Tile board[BOARD_SIZE][BOARD_SIZE]) {
    // Set all tiles to default values
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].position.row = i;
            board[i][j].position.col = j;
            board[i][j].value = 0;
            board[i][j].revealed = 0;
        }
    }

    // Place the mines randomly
    srand(time(NULL));
    for (int i = 0; i < NUM_MINES; i++) {
        int row = rand() % BOARD_SIZE;
        int col = rand() % BOARD_SIZE;
        board[row][col].value = -1;
    }

    // Calculate the values of the non-mine tiles
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].value != -1) {
                board[i][j].value = countMinesAround(board, i, j);
            }
        }
    }
}

void printBoard(Tile board[BOARD_SIZE][BOARD_SIZE]) {
    // Print the column headers
    printf("   ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);
    }
    printf("\n");

    // Print the rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].revealed) {
                if (board[i][j].value == -1) {
                    printf("* ");
                } else {
                    printf("%d ", board[i][j].value);
                }
            } else {
                printf("? ");
            }
        }
        printf("\n");
    }
}

int countMinesAround(Tile board[BOARD_SIZE][BOARD_SIZE], int row, int col) {
    int count = 0;

    // Check the tiles around the given tile
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }

            int r = row + i;
            int c = col + j;

            if (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE) {
                if (board[r][c].value == -1) {
                    count++;
                }
            }
        }
    }

    return count;
}

int playGame(Tile board[BOARD_SIZE][BOARD_SIZE]) {
    int won = 0;
    int lost = 0;

    while (!won && !lost) {
        // Get the player's input
        int row, col;
        printf("Enter a row and column to reveal: ");
        scanf("%d %d", &row, &col);

        // Reveal the tile
        board[row][col].revealed = 1;

        // Check if the tile is a mine
        if (board[row][col].value == -1) {
            lost = 1;
        } else {
            // Check if the player has won
            int numRevealed = 0;
            for (int i = 0; i < BOARD_SIZE; i++) {
                for (int j = 0; j < BOARD_SIZE; j++) {
                    if (board[i][j].revealed) {
                        numRevealed++;
                    }
                }
            }

            if (numRevealed == BOARD_SIZE * BOARD_SIZE - NUM_MINES) {
                won = 1;
            }
        }

        // Print the board
        printBoard(board);
    }

    return won;
}