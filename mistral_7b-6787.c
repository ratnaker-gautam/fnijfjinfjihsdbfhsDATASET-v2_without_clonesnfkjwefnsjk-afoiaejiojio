//MISTRAL-7B DATASET v1.0 Category: Memory Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 5
#define NUM_PAIRS 10
#define MAX_TRIES 3

typedef struct {
    char symbol;
    int is_revealed;
} cell;

void create_board(cell** board) {
    int i, j;
    *board = malloc(BOARD_SIZE * BOARD_SIZE * sizeof(cell));
    for (i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
        (*board)[i].symbol = (i % 2 == 0) ? 'X' : 'O';
        (*board)[i].is_revealed = 0;
    }
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) continue;
            swap((*board)[i * BOARD_SIZE + j], (*board)[rand() % (BOARD_SIZE * BOARD_SIZE)], sizeof(cell));
        }
    }
}

void swap(cell a, cell b, size_t size) {
    char temp;
    int temp_int;

    memcpy(&temp, &a, size);
    memcpy(&temp_int, &a.is_revealed, sizeof(int));
    memcpy(&a, &b, size);
    memcpy(&b, &a, size);
    a.is_revealed = temp_int;
    b.is_revealed = temp_int ^ 1;

    memcpy(&a.symbol, &temp, sizeof(char));
    memcpy(&b.symbol, &temp, sizeof(char));
}

void print_board(cell* board) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%c%c", (j % 2 == 0) ? '\t' : ' ', board[i * BOARD_SIZE + j].is_revealed ? board[i * BOARD_SIZE + j].symbol : '_');
        }
        printf("\n");
    }
}

int check_pair(cell* board, int x, int y) {
    if ((x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE) &&
        board[x * BOARD_SIZE + y].is_revealed &&
        board[x * BOARD_SIZE + y].symbol == board[rand() % (BOARD_SIZE * BOARD_SIZE) % BOARD_SIZE % BOARD_SIZE].symbol) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    cell* board;
    int x, y, tries = 0;

    create_board(&board);
    print_board(board);

    while (tries < MAX_TRIES) {
        printf("\nEnter row and column (X and Y respectively): ");
        scanf("%d%d", &x, &y);

        if (check_pair(board, x, y)) {
            printf("Correct!\n");
            tries++;
            if (tries == NUM_PAIRS) {
                printf("Congratulations! You have found all pairs.\n");
                break;
            }
            print_board(board);
        } else {
            printf("Incorrect. Try again.\n");
            tries++;
        }
    }

    free(board);
    return 0;
}