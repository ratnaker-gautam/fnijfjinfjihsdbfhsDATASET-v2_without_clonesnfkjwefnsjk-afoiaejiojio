//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10
#define SITE_EMPTY 0
#define SITE_FULL 1
#define DRY_SITE SITE_EMPTY
#define WET_SITE SITE_FULL
#define N_SITES SIZE * SIZE
#define N_NEIGHBORS 2 * SIZE

typedef struct {
    int x, y;
} point;

bool site_is_wet(int board[SIZE][SIZE], int x, int y) {
    return board[x][y] == WET_SITE;
}

void wet_neighbors(int board[SIZE][SIZE], int x, int y) {
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int nx = x + i, ny = y + j;
            if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
                board[nx][ny] = WET_SITE;
            }
        }
    }
}

void print_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

bool random_site_is_wet(int board[SIZE][SIZE]) {
    int x, y;
    do {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (board[x][y] == WET_SITE);
    board[x][y] = WET_SITE;
    wet_neighbors(board, x, y);
    return true;
}

bool percolation_occurs(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (site_is_wet(board, 0, i)) return true;
    }
    return false;
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = DRY_SITE;
        }
    }

    int n_wet_sites = 0;
    while (n_wet_sites < N_SITES && !percolation_occurs(board)) {
        random_site_is_wet(board);
        n_wet_sites++;
    }

    if (n_wet_sites == N_SITES) {
        printf("Percolation occurs!\n");
    } else {
        printf("Percolation does not occur.\n");
    }

    print_board(board);

    return 0;
}