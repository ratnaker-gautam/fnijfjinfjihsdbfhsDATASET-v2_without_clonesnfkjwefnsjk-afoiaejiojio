//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
#define BOARD_SIZE 8

// Define the player symbols
#define PLAYER1 'X'
#define PLAYER2 'O'

// Define the game states
#define GAME_IN_PROGRESS 0
#define PLAYER1_WINS 1
#define PLAYER2_WINS 2
#define TIE 3

// Define the function prototypes
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]);
int checkWin(char board[BOARD_SIZE][BOARD_SIZE]);
void playGame(char board[BOARD_SIZE][BOARD_SIZE]);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    char board[BOARD_SIZE][BOARD_SIZE];

    // Initialize the game board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = ' ';
        }
    }

    // Play the game
    playGame(board);

    return 0;
}

// Function to print the game board
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Print the column numbers
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    // Print the game board
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check for a win
int checkWin(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Check for a win in each row
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
        }
    }

    // Check for a win in each column
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return board[0][j] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
        }
    }

    // Check for a win in each diagonal
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
    }

    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2] == PLAYER1 ? PLAYER1_WINS : PLAYER2_WINS;
    }

    // Check for a tie
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                return GAME_IN_PROGRESS;
            }
        }
    }

    return TIE;
}

// Function to play the game
void playGame(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Get the player's names
    char player1Name[20];
    char player2Name[20];
    printf("Enter the name of player 1: ");
    scanf("%s", player1Name);
    printf("Enter the name of player 2: ");
    scanf("%s", player2Name);

    // Determine who goes first
    int firstPlayer = rand() % 2 + 1;

    // Play the game until there is a winner or a tie
    int gameState = GAME_IN_PROGRESS;
    while (gameState == GAME_IN_PROGRESS) {
        // Get the current player's move
        int row, column;
        if (firstPlayer == 1) {
            printf("%s, it's your turn: ", player1Name);
        } else {
            printf("%s, it's your turn: ", player2Name);
        }
        scanf("%d %d", &row, &column);

        // Check if the move is valid
        while (row < 1 || row > BOARD_SIZE || column < 1 || column > BOARD_SIZE || board[row - 1][column - 1] != ' ') {
            printf("Invalid move. Try again: ");
            scanf("%d %d", &row, &column);
        }

        // Make the move
        if (firstPlayer == 1) {
            board[row - 1][column - 1] = PLAYER1;
        } else {
            board[row - 1][column - 1] = PLAYER2;
        }

        // Print the game board
        printBoard(board);

        // Check for a win or a tie
        gameState = checkWin(board);
    }

    // Announce the winner
    if (gameState == PLAYER1_WINS) {
        printf("%s wins!\n", player1Name);
    } else if (gameState == PLAYER2_WINS) {
        printf("%s wins!\n", player2Name);
    } else {
        printf("Tie game!\n");
    }
}