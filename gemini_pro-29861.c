//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Board dimensions
#define ROWS 20
#define COLS 20

// Game of Life parameters
#define BIRTH_MIN 3
#define BIRTH_MAX 8
#define SURVIVE_MIN 2
#define SURVIVE_MAX 3

// Display characters
#define ALIVE 'O'
#define DEAD ' '

// Cell struct
typedef struct {
    int state;  // 0 = dead, 1 = alive
    int count;  // number of neighbors
} Cell;

// Game board
Cell board[ROWS][COLS];

// Initialize the game board
void init_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j].state = rand() % 2;  // Randomly set cell to alive or dead
            board[i][j].count = 0;  // Initialize neighbor count to 0
        }
    }
}

// Count the number of living neighbors for a given cell
int count_neighbors(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i == 0 && j == 0) || row + i < 0 || row + i >= ROWS || col + j < 0 || col + j >= COLS) {
                continue;  // Skip the current cell or cells outside the board
            }
            if (board[row + i][col + j].state == 1) {
                count++;
            }
        }
    }
    return count;
}

// Update the state of a given cell based on the rules of the Game of Life
void update_cell(int row, int col) {
    int count = count_neighbors(row, col);
    if (board[row][col].state == 1) {
        if (count < SURVIVE_MIN || count > SURVIVE_MAX) {
            board[row][col].state = 0;  // Cell dies if it has too few or too many living neighbors
        }
    } else {
        if (count >= BIRTH_MIN && count <= BIRTH_MAX) {
            board[row][col].state = 1;  // Cell is born if it has the right number of living neighbors
        }
    }
}

// Display the game board
void display_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c  ", board[i][j].state ? ALIVE : DEAD);
        }
        printf("\n");
    }
}

// Run the Game of Life
void game_of_life() {
    int iteration = 0;
    while (1) {
        printf("Iteration: %d\n", iteration++);
        display_board();

        // Update the state of each cell
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                update_cell(i, j);
            }
        }

        // Pause for a bit to see the changes
        sleep(1);
    }
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    init_board();  // Initialize the game board
    game_of_life();  // Run the Game of Life

    return 0;
}