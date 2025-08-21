//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUMBERS_COUNT 75

typedef struct {
    int number;
    int is_marked;
} BingoNumber;

typedef struct {
    BingoNumber numbers[BOARD_SIZE][BOARD_SIZE];
    int marked_count;
} BingoBoard;

void print_board(BingoBoard *board) {
    int i, j;
    printf("Your romantic bingo board:\n");
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board->numbers[i][j].number);
            board->numbers[i][j].is_marked ? printf("X") : NULL;
        }
        printf("\n");
    }
    printf("\n");
}

void mark_number(BingoBoard *board, int number) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board->numbers[i][j].number == number) {
                board->numbers[i][j].is_marked = 1;
                board->marked_count++;
                break;
            }
        }
        if (board->marked_count == BOARD_SIZE * BOARD_SIZE) {
            printf("You've won the game!\n");
            exit(EXIT_SUCCESS);
        }
        if (j == BOARD_SIZE) {
            i++;
            j = 0;
        }
    }
}

void generate_numbers(BingoNumber numbers[], int count) {
    int i, j;
    for (i = 0; i < count; i++) {
        numbers[i].number = i + 1;
    }
    srand(time(NULL));
    for (i = 0; i < count; i++) {
        j = rand() % count;
        if (numbers[i].number != numbers[j].number) {
            int temp = numbers[i].number;
            numbers[i].number = numbers[j].number;
            numbers[j].number = temp;
        }
    }
}

void simulate_game(void) {
    int i;
    BingoNumber drawn_numbers[NUMBERS_COUNT];
    BingoBoard board;

    memset(&board, 0, sizeof(BingoBoard));

    printf("Your romantic bingo adventure is about to begin!\n");
    generate_numbers(board.numbers, BOARD_SIZE * BOARD_SIZE);
    print_board(&board);

    printf("\nThe romantic caller draws the numbers:\n");
    for (i = 0; i < NUMBERS_COUNT; i++) {
        mark_number(&board, i + 1);
        print_board(&board);
        if (board.marked_count == BOARD_SIZE * BOARD_SIZE) {
            printf("You've won the game!\n");
            exit(EXIT_SUCCESS);
        }
        if (i % 5 == 0 && i != 0) {
            printf("\n");
        }
    }

    printf("Unfortunately, you didn't win this time. Better luck next time!\n");
}

int main(void) {
    simulate_game();
    return EXIT_SUCCESS;
}