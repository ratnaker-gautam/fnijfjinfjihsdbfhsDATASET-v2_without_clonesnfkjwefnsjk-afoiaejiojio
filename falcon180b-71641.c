//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define BOARD_SIZE (WIDTH * HEIGHT)

// Function prototypes
void init_board(int board[]);
void print_board(int board[]);
void update_board(int board[], int new_board[]);
void clear_board(int board[]);

int main() {
    srand(time(NULL));
    int board[BOARD_SIZE];
    init_board(board);
    int new_board[BOARD_SIZE];

    while (1) {
        system("clear");
        print_board(board);
        update_board(board, new_board);
        clear_board(board);
        for (int i = 0; i < BOARD_SIZE; i++) {
            board[i] = new_board[i];
        }
        usleep(100000);
    }

    return 0;
}

void init_board(int board[]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 2;
    }
}

void print_board(int board[]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i * WIDTH + j]);
        }
        printf("\n");
    }
}

void update_board(int board[], int new_board[]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        int x = i % WIDTH;
        int y = i / WIDTH;
        int sum = 0;
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                int index = (y + j) * WIDTH + x + k;
                if (index >= 0 && index < BOARD_SIZE) {
                    sum += board[index];
                }
            }
        }
        if (board[i] == 1 && (sum < 2 || sum > 3)) {
            new_board[i] = 0;
        } else if (board[i] == 0 && sum == 3) {
            new_board[i] = 1;
        } else {
            new_board[i] = board[i];
        }
    }
}

void clear_board(int board[]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = 0;
    }
}