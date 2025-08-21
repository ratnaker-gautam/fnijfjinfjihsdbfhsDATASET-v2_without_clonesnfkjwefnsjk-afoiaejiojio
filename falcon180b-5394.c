//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

int board[SIZE][SIZE];
int num_filled;

void init() {
    int i, j;

    srand(time(0));

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void display() {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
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
    if (x > 0 && board[x - 1][y] == 1) count++;
    if (x < SIZE - 1 && board[x + 1][y] == 1) count++;
    if (y > 0 && board[x][y - 1] == 1) count++;
    if (y < SIZE - 1 && board[x][y + 1] == 1) count++;

    return count;
}

void percolate() {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                int neighbors = count_neighbors(i, j);

                if (neighbors == 0) {
                    board[i][j] = 0;
                }
            } else if (board[i][j] == 0) {
                int neighbors = count_neighbors(i, j);

                if (neighbors >= 3) {
                    board[i][j] = 1;
                    num_filled++;
                }
            }
        }
    }
}

int main() {
    init();

    int x, y;

    for (y = 0; y < SIZE; y++) {
        for (x = 0; x < SIZE; x++) {
            if (rand() % 2 == 0) {
                board[x][y] = 1;
                num_filled++;
            }
        }
    }

    display();

    while (num_filled < 200) {
        percolate();
        display();
    }

    printf("Simulation complete!\n");

    return 0;
}