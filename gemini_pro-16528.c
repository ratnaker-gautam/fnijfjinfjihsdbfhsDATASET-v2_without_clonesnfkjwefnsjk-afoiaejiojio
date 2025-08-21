//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5

typedef struct {
    int numbers[BOARD_SIZE][BOARD_SIZE];
    int marked[BOARD_SIZE][BOARD_SIZE];
} board;

void init_board(board *b) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            b->numbers[i][j] = (rand() % 100) + 1;
            b->marked[i][j] = 0;
        }
    }
}

void print_board(board *b) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%2d ", b->numbers[i][j]);
        }
        printf("\n");
    }
}

int check_win(board *b) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (b->marked[i][j]) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        int count = 0;
        for (int i = 0; i < BOARD_SIZE; i++) {
            if (b->marked[i][j]) {
                count++;
            }
        }
        if (count == BOARD_SIZE) {
            return 1;
        }
    }

    // Check diagonals
    int count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (b->marked[i][i]) {
            count++;
        }
    }
    if (count == BOARD_SIZE) {
        return 1;
    }

    count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (b->marked[i][BOARD_SIZE - 1 - i]) {
            count++;
        }
    }
    if (count == BOARD_SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));

    board b;
    init_board(&b);

    int numbers[100];
    for (int i = 0; i < 100; i++) {
        numbers[i] = i + 1;
    }

    int drawn_numbers[100];
    int drawn_count = 0;

    while (1) {
        int index = rand() % 100;
        int number = numbers[index];

        numbers[index] = numbers[99 - drawn_count];
        numbers[99 - drawn_count] = number;

        drawn_numbers[drawn_count] = number;
        drawn_count++;

        // Mark the number on the board
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (b.numbers[i][j] == number) {
                    b.marked[i][j] = 1;
                }
            }
        }

        // Check if the board has won
        if (check_win(&b)) {
            printf("Bingo! The drawn numbers were:\n");
            for (int i = 0; i < drawn_count; i++) {
                printf("%d ", drawn_numbers[i]);
            }
            printf("\n");
            break;
        }
    }

    return 0;
}