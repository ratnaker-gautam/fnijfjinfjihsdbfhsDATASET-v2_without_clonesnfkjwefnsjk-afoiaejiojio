//GEMINI-pro DATASET v1.0 Category: Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define NUM_MINES 10

// Function prototypes
void initialize_board(char board[][BOARD_SIZE], int num_mines);
void print_board(char board[][BOARD_SIZE]);
int count_adjacent_mines(char board[][BOARD_SIZE], int row, int col);
int game_over(char board[][BOARD_SIZE]);
int win(char board[][BOARD_SIZE]);

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create the game board
    char board[BOARD_SIZE][BOARD_SIZE];

    // Initialize the board with empty cells
    initialize_board(board, NUM_MINES);

    // Print the board
    print_board(board);

    // Game loop
    while (!game_over(board) && !win(board)) {
        // Get the player's move
        int row, col;
        printf("Enter row and column (e.g. 1 2): ");
        scanf("%d %d", &row, &col);

        // Check if the player's move is valid
        if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
            printf("Invalid move. Please enter a valid row and column.\n");
            continue;
        }

        // Check if the player's move is a mine
        if (board[row][col] == '*') {
            printf("Game over! You hit a mine.\n");
            print_board(board);
            break;
        }

        // Count the number of adjacent mines
        int num_adjacent_mines = count_adjacent_mines(board, row, col);

        // Update the board with the number of adjacent mines
        board[row][col] = num_adjacent_mines + '0';

        // Print the board
        print_board(board);
    }

    // Check if the player won
    if (win(board)) {
        printf("Congratulations! You won!\n");
    }

    return 0;
}

// Function to initialize the game board with empty cells and mines
void initialize_board(char board[][BOARD_SIZE], int num_mines) {
    // Place the mines randomly on the board
    for (int i = 0; i < num_mines; i++) {
        int row = rand() % BOARD_SIZE;
        int col = rand() % BOARD_SIZE;
        board[row][col] = '*';
    }

    // Fill the rest of the board with empty cells
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] != '*') {
                board[i][j] = ' ';
            }
        }
    }
}

// Function to print the game board
void print_board(char board[][BOARD_SIZE]) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to count the number of adjacent mines
int count_adjacent_mines(char board[][BOARD_SIZE], int row, int col) {
    int num_adjacent_mines = 0;

    // Check the adjacent cells
    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {
            // Check if the cell is within the bounds of the board
            if (i >= 0 && i < BOARD_SIZE && j >= 0 && j < BOARD_SIZE) {
                // Check if the cell is a mine
                if (board[i][j] == '*') {
                    num_adjacent_mines++;
                }
            }
        }
    }

    return num_adjacent_mines;
}

// Function to check if the game is over
int game_over(char board[][BOARD_SIZE]) {
    // Check if the player hit a mine
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == '*') {
                return 1;
            }
        }
    }

    return 0;
}

// Function to check if the player won
int win(char board[][BOARD_SIZE]) {
    // Check if all the cells that are not mines have been revealed
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ' || board[i][j] == '*') {
                return 0;
            }
        }
    }

    return 1;
}