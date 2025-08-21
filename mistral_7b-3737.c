//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10
bool **board;
int open_sites;

void init_board() {
    int i, j;
    board = malloc(SIZE * sizeof(bool *));
    for (i = 0; i < SIZE; i++) {
        board[i] = calloc(SIZE, sizeof(bool));
        for (j = 0; j < SIZE; j++) {
            board[i][j] = false;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

bool site_is_open(int x, int y) {
    return board[x][y];
}

void open_site(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return;
    }
    if (!site_is_open(x, y)) {
        open_sites++;
        board[x][y] = true;
        open_neighbors(x, y);
    }
}

void open_neighbors(int x, int y) {
    int dx[4] = {-1, 0, 1, 1};
    int dy[4] = {-1, 1, 1, 0};
    int i;
    for (i = 0; i < 4; i++) {
        open_site(x + dx[i], y + dy[i]);
    }
}

bool percolation_occurred() {
    for (int i = 0; i < SIZE; i++) {
        if (site_is_open(i, 0)) {
            return true;
        }
    }
    return false;
}

int main() {
    srand(time(NULL));
    init_board();

    int x, y;
    while (open_sites < SIZE * SIZE) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        open_site(x, y);
    }

    printf("Open sites: %d\n", open_sites);
    printf("Board:\n");
    print_board();

    if (percolation_occurred()) {
        printf("Percolation occurred!\n");
    } else {
        printf("No percolation occurred.\n");
    }

    for (int i = 0; i < SIZE; i++) {
        free(board[i]);
    }
    free(board);

    return 0;
}