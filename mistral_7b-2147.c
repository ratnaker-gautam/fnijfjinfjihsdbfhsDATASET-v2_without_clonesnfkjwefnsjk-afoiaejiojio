//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define NUMBERS_COUNT 30

typedef struct {
    int numbers[NUMBERS_COUNT];
    int current;
} BingoBallGenerator;

void generate_bingo_balls(BingoBallGenerator* generator) {
    int i;
    srand(time(NULL));

    for (i = 0; i < NUMBERS_COUNT; i++) {
        generator->numbers[i] = rand() % 75 + 1;
    }

    generator->current = 0;
}

void print_bingo_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;

    printf("  ");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }

    printf("\n");

    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%d |", i + 1);
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%2d ", board[i][j]);
        }
        printf("\n");
    }
}

int check_bingo(int board[BOARD_SIZE][BOARD_SIZE], int called_number) {
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == called_number) {
                board[i][j] = -1;
                return 1;
            }
        }
    }

    return 0;
}

void simulate_bingo(BingoBallGenerator generator, int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, called_number;

    generate_bingo_balls(&generator);

    printf("Bingo Simulation:\n");
    print_bingo_board(board);

    for (i = 0; i < NUMBERS_COUNT; i++) {
        called_number = generator.numbers[generator.current];
        generator.current++;

        if (!check_bingo(board, called_number)) {
            printf("%d ", called_number);
            continue;
        }

        printf("\nNumber %d called, BINGO!", called_number);
        print_bingo_board(board);
        break;
    }
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 75 + 1;
        }
    }

    BingoBallGenerator generator;
    simulate_bingo(generator, board);

    return 0;
}