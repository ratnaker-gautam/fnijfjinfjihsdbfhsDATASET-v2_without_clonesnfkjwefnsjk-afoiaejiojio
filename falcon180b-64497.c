//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define ROWS (HEIGHT+1)
#define COLS (WIDTH+1)

int board[HEIGHT][WIDTH];

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && row + i >= 0 && row + i < HEIGHT && col + j >= 0 && col + j < WIDTH) {
                count += board[row + i][col + j];
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    init_board();
    print_board();
    for (int i = 0; i < 5; i++) {
        next_generation();
        print_board();
    }
    return 0;
}