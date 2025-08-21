//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board size
#define BOARD_SIZE 10

// Define the player symbol
#define PLAYER_SYMBOL 'X'

// Define the computer symbol
#define COMPUTER_SYMBOL 'O'

// Define the empty cell symbol
#define EMPTY_CELL_SYMBOL ' '

// Define the winning combinations
int winningCombinations[8][3] = {
    {0, 1, 2},
    {3, 4, 5},
    {6, 7, 8},
    {0, 3, 6},
    {1, 4, 7},
    {2, 5, 8},
    {0, 4, 8},
    {2, 4, 6}
};

// Define the game state
typedef enum {
    GAME_STATE_PLAYING,
    GAME_STATE_PLAYER_WON,
    GAME_STATE_COMPUTER_WON,
    GAME_STATE_DRAW
} GameState;

// Define the game board
char board[BOARD_SIZE];

// Define the current player
char currentPlayer;

// Define the random seed
int randomSeed;

// Initialize the game board
void initBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = EMPTY_CELL_SYMBOL;
    }
}

// Check if the game is over
GameState checkGameOver() {
    // Check if the player has won
    for (int i = 0; i < 8; i++) {
        if (board[winningCombinations[i][0]] == PLAYER_SYMBOL &&
            board[winningCombinations[i][1]] == PLAYER_SYMBOL &&
            board[winningCombinations[i][2]] == PLAYER_SYMBOL) {
            return GAME_STATE_PLAYER_WON;
        }
    }

    // Check if the computer has won
    for (int i = 0; i < 8; i++) {
        if (board[winningCombinations[i][0]] == COMPUTER_SYMBOL &&
            board[winningCombinations[i][1]] == COMPUTER_SYMBOL &&
            board[winningCombinations[i][2]] == COMPUTER_SYMBOL) {
            return GAME_STATE_COMPUTER_WON;
        }
    }

    // Check if the game is a draw
    int emptyCells = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i] == EMPTY_CELL_SYMBOL) {
            emptyCells++;
        }
    }

    if (emptyCells == 0) {
        return GAME_STATE_DRAW;
    }

    // Otherwise, the game is still playing
    return GAME_STATE_PLAYING;
}

// Get the player's move
int getPlayerMove() {
    int move;
    printf("Enter your move (1-9): ");
    scanf("%d", &move);
    return move - 1;
}

// Get the computer's move
int getComputerMove() {
    // Generate a random move
    int move = rand() % BOARD_SIZE;

    // Check if the move is valid
    while (board[move] != EMPTY_CELL_SYMBOL) {
        move = rand() % BOARD_SIZE;
    }

    return move;
}

// Make a move
void makeMove(int move, char symbol) {
    board[move] = symbol;
}

// Print the game board
void printBoard() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (i % 3 == 0) {
            printf("\n");
        }

        printf(" %c |", board[i]);
    }

    printf("\n\n");
}

// Play the game
void playGame() {
    // Initialize the game board
    initBoard();

    // Set the current player to the player
    currentPlayer = PLAYER_SYMBOL;

    // Set the random seed
    srand(time(NULL));

    // Get the player's name
    char playerName[20];
    printf("Enter your name: ");
    scanf("%s", playerName);

    // Play the game until it is over
    while (checkGameOver() == GAME_STATE_PLAYING) {
        // Print the game board
        printBoard();

        // Get the player's move
        int move = getPlayerMove();

        // Make the move
        makeMove(move, PLAYER_SYMBOL);

        // Check if the player has won
        if (checkGameOver() == GAME_STATE_PLAYER_WON) {
            printf("Congratulations, %s! You won!\n", playerName);
            return;
        }

        // Get the computer's move
        move = getComputerMove();

        // Make the move
        makeMove(move, COMPUTER_SYMBOL);

        // Check if the computer has won
        if (checkGameOver() == GAME_STATE_COMPUTER_WON) {
            printf("Sorry, %s! You lost!\n", playerName);
            return;
        }

        // Switch the current player
        currentPlayer = (currentPlayer == PLAYER_SYMBOL) ? COMPUTER_SYMBOL : PLAYER_SYMBOL;
    }

    // Print the game board
    printBoard();

    // Check if the game is a draw
    if (checkGameOver() == GAME_STATE_DRAW) {
        printf("It's a draw!\n");
    }
}

// Main function
int main() {
    // Play the game
    playGame();

    return 0;
}