//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 80

typedef struct {
    int x, y;
} Point;

void init(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void print_board(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int board[SIZE][SIZE], Point p) {
    int count = 0;
    int i, j;
    for (i = p.x - 1; i <= p.x + 1; i++) {
        for (j = p.y - 1; j <= p.y + 1; j++) {
            if (i >= 0 && i < SIZE && j >= 0 && j < SIZE && (i!= p.x || j!= p.y)) {
                count += board[i][j];
            }
        }
    }
    return count;
}

void next_generation(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int neighbors = count_neighbors(board, (Point) {i, j});
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    init(board);
    while (1) {
        system("clear");
        print_board(board);
        next_generation(board);
        usleep(100000);
    }
    return 0;
}