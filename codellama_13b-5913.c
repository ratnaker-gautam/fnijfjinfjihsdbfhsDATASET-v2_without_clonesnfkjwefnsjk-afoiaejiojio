//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: excited
// Game of Life - Excited Style

#include <stdio.h>

#define WIDTH 80
#define HEIGHT 25

int board[HEIGHT][WIDTH];
int next_board[HEIGHT][WIDTH];

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += board[ny][nx];
            }
        }
    }
    return count;
}

void update_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int n = count_neighbors(j, i);
            if (board[i][j] == 1) {
                if (n < 2) {
                    next_board[i][j] = 0;
                } else if (n > 3) {
                    next_board[i][j] = 0;
                } else {
                    next_board[i][j] = 1;
                }
            } else {
                if (n == 3) {
                    next_board[i][j] = 1;
                } else {
                    next_board[i][j] = 0;
                }
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

int main() {
    init_board();
    print_board();
    for (int i = 0; i < 100; i++) {
        update_board();
        print_board();
    }
    return 0;
}