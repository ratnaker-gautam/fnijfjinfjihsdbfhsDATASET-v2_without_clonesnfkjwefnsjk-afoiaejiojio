//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 9
#define BOARD_HALF_SIZE BOARD_SIZE / 2
#define BOARD_SQUARES BOARD_SIZE * BOARD_SIZE
#define BLOCK_SIZE 3

typedef int8_t Puzzle[BOARD_SQUARES];

void print_puzzle(const Puzzle puzzle) {
    for (int i = 0; i < BOARD_SQUARES; i++) {
        if (i % BOARD_SIZE == 0)
            printf("\n");
        printf("%d ", puzzle[i]);
    }
    printf("\n");
}

int validate_puzzle(const Puzzle puzzle) {
    int counts[BOARD_SIZE];

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            counts[puzzle[i * BOARD_SIZE + j] - 1]++;
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        if (counts[i] != BOARD_SIZE) {
            return 0;
        }
    }

    return 1;
}

int solve_puzzle(Puzzle puzzle) {
    int empty_squares = BOARD_SQUARES;
    int square = 0;

    while (empty_squares > 0) {
        int possible_values[BOARD_SIZE];

        for (int i = 0; i < BOARD_SIZE; i++) {
            possible_values[i] = 1;
        }
        
        int row = square / BOARD_SIZE;
        int col = square % BOARD_SIZE;
        int block_row = row / BLOCK_SIZE;
        int block_col = col / BLOCK_SIZE;

        for (int i = 0; i < BOARD_SIZE; i++) {
            int value = puzzle[row * BOARD_SIZE + i];
            if (value != 0) {
                possible_values[value - 1] = 0;
            }
            value = puzzle[i * BOARD_SIZE + col];
            if (value != 0) {
                possible_values[value - 1] = 0;
            }
        }

        for (int i = 0; i < BLOCK_SIZE; i++) {
            for (int j = 0; j < BLOCK_SIZE; j++) {
                int value = puzzle[(block_row * BLOCK_SIZE + i) * BOARD_SIZE + block_col * BLOCK_SIZE + j];
                if (value != 0) {
                    possible_values[value - 1] = 0;
                }
            }
        }

        int count = 0;
        int candidate = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            if (possible_values[i] == 1) {
                count++;
                candidate = i + 1;
            }
        }

        if (count == 1) {
            puzzle[square] = candidate;
            empty_squares--;
        }

        square = (square + 1) % BOARD_SQUARES;
    }

    return validate_puzzle(puzzle);
}

int main() {
    Puzzle puzzle = {
        5, 3, 0, 0, 7, 0, 0, 0, 0,
        6, 0, 0, 1, 9, 5, 0, 0, 0,
        0, 9, 8, 0, 0, 0, 0, 6, 0,
        8, 0, 0, 0, 6, 0, 0, 0, 3,
        4, 0, 0, 8, 0, 3, 0, 0, 1,
        7, 0, 0, 0, 2, 0, 0, 0, 6,
        0, 6, 0, 0, 0, 0, 2, 8, 0,
        0, 0, 0, 4, 1, 9, 0, 0, 5,
        0, 0, 0, 0, 8, 0, 0, 7, 9
    };

    printf("Unsolved puzzle:\n");
    print_puzzle(puzzle);

    if (solve_puzzle(puzzle)) {
        printf("Solved puzzle:\n");
        print_puzzle(puzzle);
    } else {
        printf("Puzzle could not be solved.\n");
    }

    return 0;
}