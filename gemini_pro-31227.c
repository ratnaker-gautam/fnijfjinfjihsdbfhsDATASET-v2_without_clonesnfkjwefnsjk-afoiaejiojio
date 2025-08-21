//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_ROWS 6
#define NUM_COLS 7
#define NUM_PLAYERS 2

// Structures
typedef struct {
    int row;
    int col;
} Move;

typedef struct {
    char name[20];
    char color;
    Move moves[NUM_ROWS * NUM_COLS];
    int num_moves;
} Player;

// Function prototypes
void print_board(char board[NUM_ROWS][NUM_COLS]);
int check_winner(char board[NUM_ROWS][NUM_COLS]);
void get_move(Player *player, char board[NUM_ROWS][NUM_COLS]);
void place_piece(char board[NUM_ROWS][NUM_COLS], Move move, char color);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    char board[NUM_ROWS][NUM_COLS];
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            board[i][j] = ' ';
        }
    }

    // Create the players
    Player players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Enter player %d's name: ", i + 1);
        scanf("%s", players[i].name);

        printf("Enter player %d's color (r/y): ", i + 1);
        scanf(" %c", &players[i].color);

        players[i].num_moves = 0;
    }

    // Start the game
    int winner = 0;
    while (!winner) {
        // Get the next move from each player
        for (int i = 0; i < NUM_PLAYERS; i++) {
            get_move(&players[i], board);
        }

        // Check if there is a winner
        winner = check_winner(board);
    }

    // Print the winner
    printf("The winner is %s!\n", players[winner - 1].name);

    return 0;
}

// Function to print the game board
void print_board(char board[NUM_ROWS][NUM_COLS]) {
    printf("\n");
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("| %c ", board[i][j]);
        }
        printf("|\n");
    }
    printf("\n");
}

// Function to check if there is a winner
int check_winner(char board[NUM_ROWS][NUM_COLS]) {
    // Check for horizontal wins
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS - 3; j++) {
            if (board[i][j] != ' ' &&
                board[i][j] == board[i][j + 1] &&
                board[i][j] == board[i][j + 2] &&
                board[i][j] == board[i][j + 3]) {
                return board[i][j] == 'r' ? 1 : 2;
            }
        }
    }

    // Check for vertical wins
    for (int i = 0; i < NUM_ROWS - 3; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (board[i][j] != ' ' &&
                board[i][j] == board[i + 1][j] &&
                board[i][j] == board[i + 2][j] &&
                board[i][j] == board[i + 3][j]) {
                return board[i][j] == 'r' ? 1 : 2;
            }
        }
    }

    // Check for diagonal wins
    for (int i = 0; i < NUM_ROWS - 3; i++) {
        for (int j = 0; j < NUM_COLS - 3; j++) {
            if (board[i][j] != ' ' &&
                board[i][j] == board[i + 1][j + 1] &&
                board[i][j] == board[i + 2][j + 2] &&
                board[i][j] == board[i + 3][j + 3]) {
                return board[i][j] == 'r' ? 1 : 2;
            }
        }
    }

    for (int i = 0; i < NUM_ROWS - 3; i++) {
        for (int j = 3; j < NUM_COLS; j++) {
            if (board[i][j] != ' ' &&
                board[i][j] == board[i + 1][j - 1] &&
                board[i][j] == board[i + 2][j - 2] &&
                board[i][j] == board[i + 3][j - 3]) {
                return board[i][j] == 'r' ? 1 : 2;
            }
        }
    }

    // No winner yet
    return 0;
}

// Function to get the next move from a player
void get_move(Player *player, char board[NUM_ROWS][NUM_COLS]) {
    int row, col;

    // Get the row and column of the move
    do {
        printf("%s, enter your move (row, col): ", player->name);
        scanf("%d %d", &row, &col);
    } while (row < 1 || row > NUM_ROWS || col < 1 || col > NUM_COLS || board[row - 1][col - 1] != ' ');

    // Store the move
    player->moves[player->num_moves].row = row - 1;
    player->moves[player->num_moves].col = col - 1;
    player->num_moves++;

    // Place the piece on the board
    place_piece(board, player->moves[player->num_moves - 1], player->color);
}

// Function to place a piece on the board
void place_piece(char board[NUM_ROWS][NUM_COLS], Move move, char color) {
    board[move.row][move.col] = color;
}