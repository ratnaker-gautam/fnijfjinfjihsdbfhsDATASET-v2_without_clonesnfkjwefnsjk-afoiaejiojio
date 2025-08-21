//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TABLE_ROWS 10
#define TABLE_COLS 10
#define MAX_PLAYERS 4

// Structure to represent a table cell
typedef struct {
    char value; // The value of the cell
    char marked; // Whether the cell is marked (X or O)
} table_cell_t;

// Global variables to keep track of the game state
table_cell_t table[TABLE_ROWS][TABLE_COLS];
int player_turn = 0; // The current player's turn (0 for X, 1 for O)
int game_over = 0; // Whether the game is over (1 if X won, -1 if O won, 0 if ongoing)

// Function to print the game board
void print_board() {
    for (int i = 0; i < TABLE_ROWS; i++) {
        for (int j = 0; j < TABLE_COLS; j++) {
            if (table[i][j].marked == 'X') {
                printf("X");
            } else if (table[i][j].marked == 'O') {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to get a random cell index
int get_random_cell_index() {
    int row = rand() % TABLE_ROWS;
    int col = rand() % TABLE_COLS;
    return row * TABLE_COLS + col;
}

// Function to place a mark (X or O) on a cell
void place_mark(char player, int cell_index) {
    table[cell_index / TABLE_COLS][cell_index % TABLE_COLS].marked = player;
}

// Function to check if a player has won
int check_win(char player) {
    for (int i = 0; i < TABLE_ROWS; i++) {
        if (table[i][0].marked == player && table[i][1].marked == player && table[i][2].marked == player) {
            return 1; // Player has won
        }
        if (table[0][i].marked == player && table[1][i].marked == player && table[2][i].marked == player) {
            return 1; // Player has won
        }
    }
    for (int i = 0; i < TABLE_COLS; i++) {
        if (table[0][i].marked == player && table[1][i].marked == player && table[2][i].marked == player) {
            return 1; // Player has won
        }
        if (table[i][0].marked == player && table[i][1].marked == player && table[i][2].marked == player) {
            return 1; // Player has won
        }
    }
    return 0; // No one has won
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Initialize the game board
    for (int i = 0; i < TABLE_ROWS; i++) {
        for (int j = 0; j < TABLE_COLS; j++) {
            table[i][j].value = ' ';
            table[i][j].marked = ' ';
        }
    }

    // Start the game loop
    while (!game_over) {
        // Print the game board
        print_board();

        // Get the next player's turn
        int player = player_turn % MAX_PLAYERS;
        player_turn++;

        // Place a mark on a random cell
        int cell_index = get_random_cell_index();
        place_mark(player, cell_index);

        // Check if a player has won
        if (check_win(player)) {
            game_over = -player; // O has won
        }
    }

    // Print the final game board and the winner
    print_board();
    printf("Game over! %c won.\n", (char)game_over);

    return 0;
}