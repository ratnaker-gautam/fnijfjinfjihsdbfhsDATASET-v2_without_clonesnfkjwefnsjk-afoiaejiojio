//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define BOARD_SIZE (WIDTH * HEIGHT)

int board[BOARD_SIZE];

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 2;
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i * WIDTH + j]);
        }
        printf("\n");
    }
}

void next_generation() {
    int new_board[BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        if (i > 0 && board[i - 1] == 1) count++;
        if (i < BOARD_SIZE - 1 && board[i + 1] == 1) count++;
        if (i > 0 && i < BOARD_SIZE - 1 && board[i - 1] == 1 && board[i + 1] == 1) count++;
        if (i > 0 && i < BOARD_SIZE - 1 && board[i - 1] == 1 && board[i + 1] == 1) count++;
        if (count == 3 || count == 2 && board[i] == 1) {
            new_board[i] = 1;
        } else {
            new_board[i] = 0;
        }
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = new_board[i];
    }
}

int main() {
    init_board();
    printf("Initial board:\n");
    print_board();
    for (int i = 0; i < 10; i++) {
        next_generation();
        printf("Generation %d:\n", i + 1);
        print_board();
    }
    return 0;
}