//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALLS_COUNT 30

typedef struct {
    int numbers[BOARD_SIZE][BOARD_SIZE];
    int marked[BOARD_SIZE][BOARD_SIZE];
} BingoBoard;

typedef struct {
    int numbers[BALLS_COUNT];
} Balls;

void generate_random_numbers(BingoBoard *board, Balls *balls) {
    int random_number;
    int board_index = 0;
    int balls_index = 0;

    srand(time(NULL));

    for (int i = 0; i < BALLS_COUNT; i++) {
        random_number = rand() % BOARD_SIZE * BOARD_SIZE + 1;
        balls->numbers[balls_index] = random_number;
        for (int j = 0; j < BOARD_SIZE; j++) {
            for (int k = 0; k < BOARD_SIZE; k++) {
                if (board->numbers[j][k] == random_number && board->marked[j][k] == 0) {
                    board->marked[j][k] = 1;
                    board_index++;
                    break;
                }
            }
            if (board_index >= BOARD_SIZE * BOARD_SIZE) {
                i--;
                break;
            }
        }
    }
}

void print_board(BingoBoard board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board.numbers[i][j]);
            if (board.marked[i][j] == 1) {
                printf("X ");
            }
        }
        printf("\n");
    }
}

int main() {
    BingoBoard board;
    Balls balls;

    generate_random_numbers(&board, &balls);
    print_board(board);

    for (int i = 0; i < BALLS_COUNT; i++) {
        printf("Ball number %d: %d\n", i + 1, balls.numbers[i]);
        for (int j = 0; j < BOARD_SIZE; j++) {
            for (int k = 0; k < BOARD_SIZE; k++) {
                if (balls.numbers[i] == board.numbers[j][k] && board.marked[j][k] == 0) {
                    board.marked[j][k] = 1;
                    break;
                }
            }
        }
    }

    print_board(board);

    return 0;
}