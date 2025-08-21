//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Structure to represent a Bingo board
typedef struct {
    int board[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
} BingoBoard;

// Function prototypes
void initialize_board(BingoBoard *bingo);
void print_board(const BingoBoard *bingo);
bool check_bingo(const BingoBoard *bingo);
void mark_number(BingoBoard *bingo, int number);
void draw_number(int *number);
void play_bingo();

int main() {
    play_bingo();
    return 0;
}

// Function to initialize the bingo board with random numbers
void initialize_board(BingoBoard *bingo) {
    int nums[MAX_NUMBER + 1] = {0}; // Track drawn numbers
    int column_size[BINGO_SIZE] = {0};

    srand(time(NULL)); // Seed random number generator

    // Fill the bingo board
    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            int num;
            do {
                // Draw unique number for the column
                num = rand() % (MAX_NUMBER / BINGO_SIZE) + (col * (MAX_NUMBER / BINGO_SIZE)) + 1;
            } while (nums[num] > 0); // Ensure the number hasn't been used

            nums[num]++; // Mark number as used
            bingo->board[row][col] = num; // Assign number to board
            bingo->marked[row][col] = false; // Initialize marked status
        }
    }

    // Free center cell for a standard bingo
    bingo->marked[2][2] = true; // Free space for traditional format
}

// Print the bingo board to the console
void print_board(const BingoBoard *bingo) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingo->marked[i][j]) {
                printf("[X] ");
            } else {
                printf("[%2d] ", bingo->board[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Check if there is a winning line in the bingo board
bool check_bingo(const BingoBoard *bingo) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((bingo->marked[i][0] && bingo->marked[i][1] && bingo->marked[i][2] && bingo->marked[i][3] && bingo->marked[i][4]) ||
            (bingo->marked[0][i] && bingo->marked[1][i] && bingo->marked[2][i] && bingo->marked[3][i] && bingo->marked[4][i])) {
            return true;
        }
    }

    // Check diagonals
    if ((bingo->marked[0][0] && bingo->marked[1][1] && bingo->marked[2][2] && bingo->marked[3][3] && bingo->marked[4][4]) ||
        (bingo->marked[0][4] && bingo->marked[1][3] && bingo->marked[2][2] && bingo->marked[3][1] && bingo->marked[4][0])) {
        return true;
    }

    return false;
}

// Mark the drawn number on the bingo board
void mark_number(BingoBoard *bingo, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (bingo->board[i][j] == number) {
                bingo->marked[i][j] = true;
                return;
            }
        }
    }
}

// Draw a number for the bingo game
void draw_number(int *number) {
    *number = rand() % MAX_NUMBER + 1; // Draw number between 1 and 75
}

// Main loop for playing Bingo
void play_bingo() {
    BingoBoard bingo;
    initialize_board(&bingo);
    int drawn_number;
    bool won = false;

    printf("Welcome to Bingo!\n");
    while (!won) {
        draw_number(&drawn_number);
        printf("Drawn number: %d\n", drawn_number);
        mark_number(&bingo, drawn_number);
        print_board(&bingo);

        won = check_bingo(&bingo);
        if (won) {
            printf("BINGO! You've won!\n");
        } else {
            printf("No Bingo yet, keep playing!\n");
        }

        // Adding a small delay for players
        for (volatile int i = 0; i < 100000000; i++) {}
    }
}