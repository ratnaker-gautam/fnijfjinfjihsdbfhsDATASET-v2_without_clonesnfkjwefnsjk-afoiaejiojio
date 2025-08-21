//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BOARD_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x;
    int y;
    int age;
} Cell;

Cell board[BOARD_SIZE];

void initBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i].age = 0;
    }
}

void printBoard() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = y * WIDTH + x;
            if (board[index].age == 0) {
                printf(".");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        int x = board[i].x;
        int y = board[i].y;
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                int index = (y + j) * WIDTH + (x + k);
                if (index >= 0 && index < BOARD_SIZE) {
                    count += board[index].age;
                }
            }
        }
        if (board[i].age == 0 && count == 3) {
            board[i].age = 1;
        } else if (board[i].age == 1 && (count == 2 || count == 3)) {
            board[i].age = 1;
        } else if (board[i].age == 1 && count < 2) {
            board[i].age = 0;
        } else if (board[i].age == 1 && count > 3) {
            board[i].age = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            board[i * WIDTH + j].age = rand() % 2;
        }
    }
    while (1) {
        printBoard();
        nextGeneration();
        usleep(100000);
    }
    return 0;
}