//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

// Function to initialize Game of Life board
void init_board(int board[8][8]) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = 0;
        }
    }
}

// Function to display the Game of Life board
void display_board(int board[8][8]) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is alive in the next generation
int check_cell(int board[8][8], int i, int j) {
    int live_neighbors = 0;
    int temp = board[i][j];

    // Check horizontal neighbors
    for (int k = -1; k <= 1; k++) {
        if (i + k < 0 || i + k >= 8 || j + k < 0 || j + k >= 8) {
            continue;
        }
        live_neighbors += board[i + k][j + k];
    }

    // Check vertical neighbors
    for (int k = -1; k <= 1; k++) {
        if (i + k < 0 || i + k >= 8 || j - k < 0 || j - k >= 8) {
            continue;
        }
        live_neighbors += board[i + k][j - k];
    }

    // Check diagonal neighbors
    if (i + 1 < 8 && j + 1 < 8) {
        live_neighbors += board[i + 1][j + 1];
    }
    if (i + 1 < 8 && j - 1 >= 0) {
        live_neighbors += board[i + 1][j - 1];
    }
    if (i - 1 >= 0 && j + 1 < 8) {
        live_neighbors += board[i - 1][j + 1];
    }
    if (i - 1 >= 0 && j - 1 >= 0) {
        live_neighbors += board[i - 1][j - 1];
    }

    // Check if the cell should be alive in the next generation
    if (temp == 1 && live_neighbors == 2 || temp == 0 && live_neighbors == 3) {
        return 1;
    }
    return 0;
}

// Function to update the Game of Life board
void update_board(int board[8][8]) {
    int new_board[8][8];

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            new_board[i][j] = check_cell(board, i, j);
        }
    }

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Function to run the Game of Life
void run_game_of_life(int board[8][8], int iterations) {
    for (int i = 0; i < iterations; i++) {
        update_board(board);
        display_board(board);
    }
}

// Main function
int main() {
    int board[8][8] = {
        {1, 1, 0, 0, 0, 0, 0, 0},
        {1, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 0, 0, 0},
        {0, 0, 1, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
    };

    run_game_of_life(board, 10);

    return 0;
}