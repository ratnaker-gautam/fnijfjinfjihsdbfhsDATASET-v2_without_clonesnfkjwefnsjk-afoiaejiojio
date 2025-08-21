//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int board[SIZE][SIZE];
int num_sites;

void init_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void init_random(int density) {
    srand(time(NULL));
    num_sites = (SIZE * SIZE) * density;
    for (int i = 0; i < num_sites; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y] == 1);
        board[x][y] = 1;
    }
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                count++;
                if (i > 0 && board[i - 1][j] == 0) {
                    board[i - 1][j] = 1;
                }
                if (i < SIZE - 1 && board[i + 1][j] == 0) {
                    board[i + 1][j] = 1;
                }
                if (j > 0 && board[i][j - 1] == 0) {
                    board[i][j - 1] = 1;
                }
                if (j < SIZE - 1 && board[i][j + 1] == 0) {
                    board[i][j + 1] = 1;
                }
            }
        }
    }
    printf("There are %d occupied sites.\n", count);
}

int main() {
    init_board();
    int density;
    printf("Enter the density (0-100): ");
    scanf("%d", &density);
    init_random(density);
    printf("Initial board:\n");
    print_board();
    percolate();
    printf("Final board:\n");
    print_board();
    return 0;
}