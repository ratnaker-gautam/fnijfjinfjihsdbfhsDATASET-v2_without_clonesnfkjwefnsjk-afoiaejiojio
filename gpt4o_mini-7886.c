//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_ROUNDS 10
#define TABLE_SIZE 10

// Function: Display the game table
void display_table(int table[TABLE_SIZE][TABLE_SIZE], int players) {
    printf("\nGame Table:\n");
    printf("  ");
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf(" %2d ", i);
    }
    printf("\n");
    
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("%2d ", i);
        for (int j = 0; j < TABLE_SIZE; j++) {
            if (table[i][j] == -1) {
                printf(" . ");
            } else {
                printf(" %d ", table[i][j]);
            }
        }
        printf("\n");
    }
}

// Function: Initialize the game
void initialize_table(int table[TABLE_SIZE][TABLE_SIZE]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        for (int j = 0; j < TABLE_SIZE; j++) {
            table[i][j] = -1; // -1 indicates unoccupied
        }
    }
}

// Function: Execute a player's move
int make_move(int table[TABLE_SIZE][TABLE_SIZE], int player, int x, int y) {
    if (x < 0 || x >= TABLE_SIZE || y < 0 || y >= TABLE_SIZE || table[x][y] != -1) {
        printf("Invalid move for player %d!\n", player);
        return 0; // Invalid move
    }
    
    table[x][y] = player; // Mark the table with player's number
    return 1; // Successful move
}

// Function: Check for a winner
int check_winner(int table[TABLE_SIZE][TABLE_SIZE], int players) {
    for (int i = 0; i < players; i++) {
        // Check rows, columns, and diagonals for a winner
        for (int row = 0; row < TABLE_SIZE; row++) {
            int row_count = 0;
            for (int col = 0; col < TABLE_SIZE; col++) {
                if (table[row][col] == i) row_count++;
            }
            if (row_count == TABLE_SIZE) return i;
        }
        for (int col = 0; col < TABLE_SIZE; col++) {
            int col_count = 0;
            for (int row = 0; row < TABLE_SIZE; row++) {
                if (table[row][col] == i) col_count++;
            }
            if (col_count == TABLE_SIZE) return i;
        }
    }
    
    // Check diagonals
    for (int i = 0; i < players; i++) {
        int diag1_count = 0, diag2_count = 0;
        for (int j = 0; j < TABLE_SIZE; j++) {
            if (table[j][j] == i) diag1_count++;
            if (table[j][TABLE_SIZE - 1 - j] == i) diag2_count++;
        }
        if (diag1_count == TABLE_SIZE || diag2_count == TABLE_SIZE) return i;
    }
    
    return -1; // No winner yet
}

// Function: Randomly decide the movement coordinates
void random_move(int *x, int *y) {
    *x = rand() % TABLE_SIZE;
    *y = rand() % TABLE_SIZE;
}

// Main game function
int main() {
    int table[TABLE_SIZE][TABLE_SIZE];
    int rounds = MAX_ROUNDS;
    int players = MAX_PLAYERS;
    int player_wins[MAX_PLAYERS] = {0};
    int current_player = 0;

    srand(time(NULL)); // Seed random number generator
    initialize_table(table);

    while (rounds > 0) {
        display_table(table, players);

        int x, y;
        random_move(&x, &y);
        
        printf("Player %d is attempting move at (%d, %d)\n", current_player, x, y);

        if (make_move(table, current_player, x, y)) {
            int winner = check_winner(table, players);
            if (winner != -1) {
                printf("Player %d wins!\n", winner);
                player_wins[winner]++;
                break; // Game ends after one player wins
            }

            current_player = (current_player + 1) % players; // Switch turn
            rounds--;
        }
    }

    printf("\nFinal Game Table:\n");
    display_table(table, players);

    for (int i = 0; i < players; i++) {
        printf("Player %d wins: %d times\n", i, player_wins[i]);
    }

    return 0;
}