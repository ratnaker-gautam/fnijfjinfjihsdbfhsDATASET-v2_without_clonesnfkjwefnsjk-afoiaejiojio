//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

char board[SIZE][SIZE];
int num_live_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            if (board[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE])
                count++;
        }
    }
    return count;
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j])
                printf("*");
            else
                printf(" ");
        }
        printf("\n");
    }
}

void next_generation() {
    char temp[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int live_neighbors = num_live_neighbors(i, j);
            if (board[i][j]) {
                if (live_neighbors < 2)
                    temp[i][j] = 0;
                else if (live_neighbors > 3)
                    temp[i][j] = 0;
                else
                    temp[i][j] = 1;
            } else {
                if (live_neighbors == 3)
                    temp[i][j] = 1;
                else
                    temp[i][j] = 0;
            }
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = temp[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
    int num_generations = 0;
    while (1) {
        print_board();
        next_generation();
        num_generations++;
        if (num_generations == 100)
            break;
    }
    return 0;
}