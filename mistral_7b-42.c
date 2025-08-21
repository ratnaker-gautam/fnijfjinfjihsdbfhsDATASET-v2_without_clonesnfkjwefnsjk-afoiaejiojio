//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUMBERS_COUNT 75

typedef struct {
    int numbers[NUMBERS_COUNT];
    int called[NUMBERS_COUNT];
} BingoMachine;

void bingo_machine_init(BingoMachine *machine) {
    int i;

    srand(time(NULL));

    for (i = 0; i < NUMBERS_COUNT; i++) {
        machine->numbers[i] = i + 1;
        machine->called[i] = 0;
    }
}

void print_bingo_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j;

    printf(" +-------+-------+-------+-------+-------+\n");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf(" |");
        for (j = 0; j < BOARD_SIZE; j++) {
            if (j > 0)
                printf(" %2d|", board[i][j]);
            else
                printf(" %2s|", i > 0 ? "---+" : "   |");
        }
        printf(" |\n");
        if (i < BOARD_SIZE - 1)
            printf(" +-------+-------+-------+-------+-------+\n");
    }
}

void generate_random_number(BingoMachine *machine, int *number) {
    int i;

    do {
        *number = rand() % (NUMBERS_COUNT - 1) + 1;
        i = *number - 1;
    } while (machine->called[i]);

    machine->called[i] = 1;
}

int check_bingo(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j, bingo = 1;

    for (i = 0; i < BOARD_SIZE && bingo; i++)
        for (j = 0; j < BOARD_SIZE && bingo; j++)
            if (!board[i][j])
                bingo = 0;

    return bingo;
}

int main() {
    int board[BOARD_SIZE][BOARD_SIZE], bingo;
    BingoMachine machine;

    bingo_machine_init(&machine);

    printf("Your Bingo Board:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % (NUMBERS_COUNT - 1) + 1;
            printf(" %2d|", board[i][j]);
        }
        printf(" |\n");
        if (i < BOARD_SIZE - 1)
            printf(" +-------+-------+-------+-------+-------+\n");
    }

    printf("\nCalling Bingo Numbers:\n");
    while (!bingo) {
        generate_random_number(&machine, NULL);
        int number = machine.numbers[rand() % (NUMBERS_COUNT - 1)];
        printf(" %d\n", number);

        for (int i = 0; i < BOARD_SIZE; i++)
            for (int j = 0; j < BOARD_SIZE; j++)
                if (number == board[i][j])
                    board[i][j] = -1;

        bingo = check_bingo(board);
        if (bingo) {
            printf("BINGO! You win!\n");
            break;
        }
    }

    return 0;
}