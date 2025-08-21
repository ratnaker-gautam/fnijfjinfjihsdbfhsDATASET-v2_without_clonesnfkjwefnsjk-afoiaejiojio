//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

typedef struct {
    int num;
    int marked;
} cell;

typedef struct {
    cell grid[BINGO_SIZE][BINGO_SIZE];
} board;

void generate_board(board *b) {
    int i, j;
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            b->grid[i][j].num = rand() % 90 + 1;
            b->grid[i][j].marked = 0;
        }
    }
}

void print_board(board *b) {
    int i, j;
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", b->grid[i][j].num);
        }
        printf("\n");
    }
}

int check_bingo(board *b) {
    int i, j;
    // Check rows
    for (i = 0; i < BINGO_SIZE; i++) {
        int count = 0;
        for (j = 0; j < BINGO_SIZE; j++) {
            if (b->grid[i][j].marked) {
                count++;
            }
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (j = 0; j < BINGO_SIZE; j++) {
        int count = 0;
        for (i = 0; i < BINGO_SIZE; i++) {
            if (b->grid[i][j].marked) {
                count++;
            }
        }
        if (count == BINGO_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count1 = 0;
    int count2 = 0;
    for (i = 0; i < BINGO_SIZE; i++) {
        if (b->grid[i][i].marked) {
            count1++;
        }
        if (b->grid[i][BINGO_SIZE - 1 - i].marked) {
            count2++;
        }
    }
    if (count1 == BINGO_SIZE || count2 == BINGO_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create a bingo board
    board b;
    generate_board(&b);

    // Print the board
    printf("B I N G O\n");
    printf("==========\n");
    print_board(&b);

    // Play the game
    int num;
    while (!check_bingo(&b)) {
        // Get a random number
        num = rand() % 90 + 1;
        printf("Drawn number: %d\n", num);

        // Mark the number on the board
        int i, j;
        for (i = 0; i < BINGO_SIZE; i++) {
            for (j = 0; j < BINGO_SIZE; j++) {
                if (b.grid[i][j].num == num) {
                    b.grid[i][j].marked = 1;
                }
            }
        }

        // Print the board
        print_board(&b);
    }

    // Check for bingo
    if (check_bingo(&b)) {
        printf("BINGO!\n");
    } else {
        printf("No bingo.\n");
    }

    return 0;
}