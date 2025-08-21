//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Table size
#define SIZE 10

// Player types
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Game states
#define STATE_PLAYING 0
#define STATE_X_WINS 1
#define STATE_O_WINS 2
#define STATE_TIE 3

// Function prototypes
void initializeTable(char table[][SIZE]);
void printTable(char table[][SIZE]);
int checkGameState(char table[][SIZE]);
void getMove(char table[][SIZE], char player);

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Initialize table
    char table[SIZE][SIZE];
    initializeTable(table);

    // Game state
    int state = STATE_PLAYING;

    // Current player
    char player = PLAYER_X;

    // Game loop
    while (state == STATE_PLAYING) {
        // Print table
        printTable(table);

        // Get move
        getMove(table, player);

        // Check game state
        state = checkGameState(table);

        // Switch player
        if (player == PLAYER_X) {
            player = PLAYER_O;
        } else {
            player = PLAYER_X;
        }
    }

    // Print final message
    switch (state) {
        case STATE_X_WINS:
            printf("Player X wins!\n");
            break;
        case STATE_O_WINS:
            printf("Player O wins!\n");
            break;
        case STATE_TIE:
            printf("Tie!\n");
            break;
    }

    return 0;
}

// Initialize table
void initializeTable(char table[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            table[i][j] = ' ';
        }
    }
}

// Print table
void printTable(char table[][SIZE]) {
    printf("  ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", table[i][j]);
        }
        printf("\n");
    }
}

// Check game state
int checkGameState(char table[][SIZE]) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        if (table[i][0] != ' ' && table[i][0] == table[i][1] && table[i][1] == table[i][2]) {
            return table[i][0] == PLAYER_X ? STATE_X_WINS : STATE_O_WINS;
        }
    }

    // Check columns
    for (int i = 0; i < SIZE; i++) {
        if (table[0][i] != ' ' && table[0][i] == table[1][i] && table[1][i] == table[2][i]) {
            return table[0][i] == PLAYER_X ? STATE_X_WINS : STATE_O_WINS;
        }
    }

    // Check diagonals
    if (table[0][0] != ' ' && table[0][0] == table[1][1] && table[1][1] == table[2][2]) {
        return table[0][0] == PLAYER_X ? STATE_X_WINS : STATE_O_WINS;
    }

    if (table[0][2] != ' ' && table[0][2] == table[1][1] && table[1][1] == table[2][0]) {
        return table[0][2] == PLAYER_X ? STATE_X_WINS : STATE_O_WINS;
    }

    // Check if there are any empty cells
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (table[i][j] == ' ') {
                return STATE_PLAYING;
            }
        }
    }

    // Tie
    return STATE_TIE;
}

// Get move
void getMove(char table[][SIZE], char player) {
    int row, col;

    do {
        printf("Player %c, enter row and column (1-3): ", player);
        scanf("%d %d", &row, &col);
    } while (row < 1 || row > SIZE || col < 1 || col > SIZE || table[row - 1][col - 1] != ' ');

    table[row - 1][col - 1] = player;
}