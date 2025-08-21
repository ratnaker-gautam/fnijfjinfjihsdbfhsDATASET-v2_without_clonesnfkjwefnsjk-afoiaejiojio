//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: puzzling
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
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", board[y * WIDTH + x]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + WIDTH) % WIDTH;
            int ny = (y + j + HEIGHT) % HEIGHT;
            if (i == 0 && j == 0)
                continue;
            count += board[ny * WIDTH + nx];
        }
    }
    return count;
}

void next_generation() {
    int new_board[BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        int n = 0;
        if (board[i] == 1) {
            n = 3;
        } else if (board[i] == 0) {
            n = 2;
        }
        new_board[i] = n;
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        int n = 0;
        int c = count_neighbors(i / WIDTH, i % HEIGHT);
        if (new_board[i] == 3 && (c < 2 || c > 3)) {
            n = 0;
        } else if (new_board[i] == 3 && c == 2 || c == 3) {
            n = 1;
        } else if (new_board[i] == 2 && c == 3) {
            n = 1;
        }
        new_board[i] = n;
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = new_board[i];
    }
}

int main() {
    init_board();
    int generation = 0;
    while (1) {
        printf("Generation %d\n", generation++);
        print_board();
        next_generation();
        usleep(100000);
    }
    return 0;
}