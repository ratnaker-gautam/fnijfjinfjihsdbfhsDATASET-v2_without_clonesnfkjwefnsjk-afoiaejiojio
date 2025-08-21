//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 4
#define MAX_PAIRS (SIZE * SIZE) / 2

// Game board
char board[SIZE][SIZE];
char revealed[SIZE][SIZE];
char symbols[MAX_PAIRS] = {'!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '-', '=', '+'};

// Initialize random seed
void init_random() {
    srand(time(NULL));
}

// Initialize the game board with pairs of symbols
void init_board() {
    int index1, index2;

    // Fill the board with pairs of symbols
    for (int i = 0; i < MAX_PAIRS; i++) {
        index1 = rand() % (SIZE * SIZE);
        while (board[index1 / SIZE][index1 % SIZE] != 0) {
            index1 = rand() % (SIZE * SIZE);
        }
        board[index1 / SIZE][index1 % SIZE] = symbols[i];

        index2 = rand() % (SIZE * SIZE);
        while (board[index2 / SIZE][index2 % SIZE] != 0 || index2 == index1) {
            index2 = rand() % (SIZE * SIZE);
        }
        board[index2 / SIZE][index2 % SIZE] = symbols[i];
    }
}

// Print the current state of the game board
void print_board() {
    printf("Current board state:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf("%c ", board[i][j]);
            } else {
                printf("? ");
            }
        }
        printf("\n");
    }
}

// Reveal a symbol on the board
int reveal(int row, int col) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || revealed[row][col]) {
        return 0;
    }
    revealed[row][col] = 1;
    return 1;
}

// Check if two revealed symbols match
int check_match(int row1, int col1, int row2, int col2) {
    return board[row1][col1] == board[row2][col2];
}

// Main game loop
void memory_game() {
    int pairs_found = 0;

    memset(revealed, 0, sizeof(revealed));

    while (pairs_found < MAX_PAIRS) {
        print_board();
        
        int row1, col1, row2, col2;
        printf("Enter coordinates of first card (row col): ");
        scanf("%d %d", &row1, &col1);
        reveal(row1, col1);
        print_board();

        printf("Enter coordinates of second card (row col): ");
        scanf("%d %d", &row2, &col2);
        reveal(row2, col2);
        print_board();

        if (check_match(row1, col1, row2, col2)) {
            printf("It's a match!\n");
            pairs_found++;
        } else {
            printf("Not a match. Try again.\n");
            revealed[row1][col1] = 0; // Hide the first card
            revealed[row2][col2] = 0; // Hide the second card
        }
    }

    printf("Congratulations! You've found all pairs!\n");
}

int main() {
    init_random();
    init_board();
    memory_game();
    return 0;
}