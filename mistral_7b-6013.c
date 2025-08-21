//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define NUMBERS_COUNT 75

typedef struct {
    int numbers[NUMBERS_COUNT];
    int called[NUMBERS_COUNT];
} BingoBallSet;

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int called[BOARD_SIZE][BOARD_SIZE];
    int rows_completed;
    int columns_completed;
} BingoBoard;

void print_board(BingoBoard *board) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; ++i) {
        for (j = 0; j < BOARD_SIZE; ++j) {
            if (board->called[i][j]) {
                printf(" X ");
            } else {
                printf("%2d ", board->board[i][j]);
            }
        }
        printf("\n");
    }
}

void print_numbers(BingoBallSet *balls) {
    int i;
    printf("Uncalled numbers:\n");
    for (i = 0; i < NUMBERS_COUNT; ++i) {
        if (!balls->called[i]) {
            printf("%2d ", balls->numbers[i]);
        }
    }
}

void generate_balls(BingoBallSet *balls) {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUMBERS_COUNT; ++i) {
        balls->numbers[i] = i + 1;
        balls->called[i] = 0;
    }
    for (i = 0; i < NUMBERS_COUNT; ++i) {
        if (balls->called[rand() % NUMBERS_COUNT]) {
            --i;
        } else {
            balls->called[i] = 1;
        }
    }
}

void mark_number(BingoBoard *board, int x, int y) {
    if (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE) {
        board->called[y][x] = 1;
        board->board[y][x] = -1;
        if (x + 1 < BOARD_SIZE && !board->called[y][x + 1]) {
            ++board->columns_completed;
        }
        if (y + 1 < BOARD_SIZE && !board->called[y + 1][x]) {
            ++board->rows_completed;
        }
        if (board->rows_completed == BOARD_SIZE && board->columns_completed == BOARD_SIZE) {
            printf("\nBINGO! You've won!\n");
            exit(EXIT_SUCCESS);
        }
    } else {
        printf("Invalid coordinates: %d, %d\n", x, y);
    }
}

void simulate_bingo(void) {
    BingoBallSet balls;
    BingoBoard board;
    int i, j, x, y;

    generate_balls(&balls);
    print_numbers(&balls);

    for (i = 0; i < NUMBERS_COUNT; ++i) {
        mark_number(&board, rand() % BOARD_SIZE, rand() % BOARD_SIZE);
        if (board.rows_completed == BOARD_SIZE || board.columns_completed == BOARD_SIZE) {
            printf("\nBINGO! You've won!\n");
            exit(EXIT_SUCCESS);
        }
        print_board(&board);
    }

    printf("\nYou lost :(\n");
    exit(EXIT_FAILURE);
}

int main(void) {
    simulate_bingo();
    return EXIT_SUCCESS;
}