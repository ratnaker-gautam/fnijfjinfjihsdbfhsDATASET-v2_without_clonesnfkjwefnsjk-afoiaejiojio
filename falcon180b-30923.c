//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 20
#define COL 40
#define NEIGHBORS 8

int board[ROW][COL];
int count_neighbors(int x, int y) {
    int neighbors = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i, ny = y + j;
            if (nx >= 0 && nx < ROW && ny >= 0 && ny < COL) {
                neighbors += board[nx][ny];
            }
        }
    }
    return neighbors;
}

void update_board() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            int neighbors = count_neighbors(i, j);
            if (board[i][j] == 1 && neighbors < 2) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            } else {
                board[i][j] = board[i][j];
            }
        }
    }
}

void print_board() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            board[i][j] = rand() % 2;
        }
    }
    int generation = 0;
    while (1) {
        printf("Generation %d:\n", generation);
        print_board();
        update_board();
        generation++;
        if (generation == 100) {
            break;
        }
    }
    return 0;
}