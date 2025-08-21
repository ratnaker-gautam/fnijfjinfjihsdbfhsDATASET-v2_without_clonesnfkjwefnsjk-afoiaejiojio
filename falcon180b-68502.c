//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BOARD_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x;
    int y;
    int age;
    char symbol;
} Cell;

void init_board(Cell board[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[i].x = i % WIDTH;
        board[i].y = i / WIDTH;
        board[i].age = 0;
        board[i].symbol = '.';
    }
}

void print_board(const Cell board[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        printf("%c", board[i].symbol);
    }
    printf("\n");
}

void next_generation(Cell board[BOARD_SIZE]) {
    Cell new_board[BOARD_SIZE];

    for (int i = 0; i < BOARD_SIZE; ++i) {
        int count = 0;
        for (int j = -1; j <= 1; ++j) {
            for (int k = -1; k <= 1; ++k) {
                int index = (i + j + k) % BOARD_SIZE;
                if (board[index].symbol == 'O') {
                    ++count;
                }
            }
        }

        if (board[i].symbol == 'O' && count == 2 || count == 3) {
            new_board[i].symbol = 'O';
        } else if (board[i].symbol == '.' && count == 3) {
            new_board[i].symbol = 'O';
        } else {
            new_board[i].symbol = '.';
        }

        new_board[i].age = board[i].age + 1;
    }

    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[i] = new_board[i];
    }
}

int main() {
    srand(time(NULL));

    Cell board[BOARD_SIZE];
    init_board(board);

    while (1) {
        print_board(board);
        next_generation(board);
        usleep(100000);
    }

    return 0;
}