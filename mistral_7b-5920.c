//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUMBERS_COUNT 75

typedef struct {
    int num;
    int is_called;
} number;

typedef struct {
    number numbers[BOARD_SIZE][BOARD_SIZE];
} board;

void print_board(board b) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d%c", b.numbers[i][j].num, j == BOARD_SIZE - 1 ? '\n' : ' ');
            b.numbers[i][j].is_called = 1;
        }
    }
}

void generate_numbers(number numbers[]) {
    int i;
    for (i = 0; i < NUMBERS_COUNT; i++) {
        numbers[i].num = i + 1;
        numbers[i].is_called = 0;
    }
}

void shuffle_numbers(number numbers[]) {
    int i, j, temp;
    for (i = 0; i < NUMBERS_COUNT; i++) {
        j = rand() % (NUMBERS_COUNT - i) + i;
        temp = numbers[i].num;
        numbers[i].num = numbers[j].num;
        numbers[j].num = temp;
    }
}

int main() {
    srand(time(NULL));
    number bingo_numbers[NUMBERS_COUNT];
    board player_board;

    generate_numbers(bingo_numbers);
    shuffle_numbers(bingo_numbers);

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            player_board.numbers[i][j].num = bingo_numbers[rand() % NUMBERS_COUNT].num;
        }
    }

    printf("Player's board:\n");
    print_board(player_board);

    int called_numbers_count = 0;
    int called_number;

    while (called_numbers_count < BOARD_SIZE * BOARD_SIZE) {
        called_number = bingo_numbers[rand() % NUMBERS_COUNT].num;
        printf("Number %d called\n", called_number);

        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (player_board.numbers[i][j].num == called_number) {
                    player_board.numbers[i][j].is_called = 1;
                    called_numbers_count++;
                    break;
                }
            }
        }
    }

    printf("Bingo! Player's board:\n");
    print_board(player_board);

    return 0;
}