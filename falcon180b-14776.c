//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 50

int board[SIZE][SIZE];
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            count += board[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE];
        }
    }
    return count;
}

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int x, y;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
    while (1) {
        print_board();
        printf("Press enter to continue...\n");
        scanf("%c", &x);
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                int neighbors = count_neighbors(i, j);
                if (board[i][j] == 1 && neighbors < 2) {
                    board[i][j] = 0;
                } else if (board[i][j] == 0 && neighbors == 3) {
                    board[i][j] = 1;
                }
            }
        }
    }
    return 0;
}