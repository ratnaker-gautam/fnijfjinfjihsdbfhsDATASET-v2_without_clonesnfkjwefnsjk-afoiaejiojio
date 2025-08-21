//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUMBERS_COUNT 75

typedef struct {
    int numbers[BOARD_SIZE][BOARD_SIZE];
    int markers[BOARD_SIZE][BOARD_SIZE];
} BingoBoard;

void print_board(BingoBoard board) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            printf("%d%c", board.numbers[i][j], j == BOARD_SIZE - 1 ? '\n' : ' ');
            board.markers[i][j] = (i == 2 && j == 2) ? 1 : 0; // Mark the middle number as checked
        }
    }
}

int generate_random_number() {
    return rand() % NUMBERS_COUNT + 1;
}

int check_bingo(BingoBoard board) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (!board.markers[i][j]) {
                return 0;
            }
        }
    }

    return 1;
}

void simulate_bingo_game(void) {
    srand(time(NULL)); // Seed the random number generator with the current time

    BingoBoard board;

    // Initialize the board with random numbers
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board.numbers[i][j] = generate_random_number();
            printf("%d%c", board.numbers[i][j], j == BOARD_SIZE - 1 ? '\n' : ' ');
        }
    }

    int called_numbers[NUMBERS_COUNT] = { 0 };

    printf("\nSimulating Bingo game...\n");

    while (1) {
        int called_number = generate_random_number();
        printf("Called number: %d\n", called_number);

        for (int i = 0; i < BOARD_SIZE; ++i) {
            for (int j = 0; j < BOARD_SIZE; ++j) {
                if (board.numbers[i][j] == called_number && !board.markers[i][j]) {
                    board.markers[i][j] = 1;
                    if (check_bingo(board)) {
                        printf("BINGO!!! Game over!\n");
                        break;
                    }
                    break;
                }
            }
        }

        // Check if all numbers have been called
        if (check_bingo(board)) {
            printf("BINGO!!! Game over!\n");
            break;
        }

        // Print the board after each called number
        print_board(board);
    }
}

int main() {
    simulate_bingo_game();
    return 0;
}