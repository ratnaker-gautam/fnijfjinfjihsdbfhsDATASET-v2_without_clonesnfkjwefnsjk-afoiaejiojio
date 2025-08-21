//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define W 80
#define H 25

void init(int board[H][W]) {
    int i, j;
    for (i = 0; i < H; ++i) {
        for (j = 0; j < W; ++j) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[H][W]) {
    int i, j;
    for (i = 0; i < H; ++i) {
        for (j = 0; j < W; ++j) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int board[H][W]) {
    int new_board[H][W];
    int i, j, k, count;

    for (i = 0; i < H; ++i) {
        for (j = 0; j < W; ++j) {
            count = 0;
            for (k = -1; k <= 1; ++k) {
                for (int l = -1; l <= 1; ++l) {
                    if ((i + k >= 0) && (i + k < H) && (j + l >= 0) && (j + l < W)) {
                        count += board[i + k][j + l];
                    }
                }
            }
            if (board[i][j] == 1) {
                if (count < 2) {
                    new_board[i][j] = 0;
                } else if (count > 3) {
                    new_board[i][j] = 0;
                } else {
                    new_board[i][j] = 1;
                }
            } else {
                if (count == 3) {
                    new_board[i][j] = 1;
                } else {
                    new_board[i][j] = 0;
                }
            }
        }
    }

    for (i = 0; i < H; ++i) {
        for (j = 0; j < W; ++j) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    int board[H][W];
    int x, y;

    srand(time(NULL));
    init(board);

    while (1) {
        system("clear");
        print_board(board);
        printf("Press any key to continue...\n");
        getchar();
        next_generation(board);
    }

    return 0;
}