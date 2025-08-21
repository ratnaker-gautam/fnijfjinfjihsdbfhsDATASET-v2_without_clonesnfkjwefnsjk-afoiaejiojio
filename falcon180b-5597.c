//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_DROPS 10000

int board[MAX_SIZE][MAX_SIZE];
int drops = 0;
int num_sites = 0;

void init_board() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            board[i][j] = -1;
        }
    }
}

void add_site(int x, int y) {
    board[x][y] = 0;
    num_sites++;
}

void percolate() {
    int x, y;
    for (int i = 0; i < num_sites; i++) {
        x = rand() % MAX_SIZE;
        y = rand() % MAX_SIZE;
        if (board[x][y] == 0) {
            board[x][y] = 1;
            drops++;
        }
    }
}

void display_board() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == -1) {
                printf("-");
            } else if (board[i][j] == 0) {
                printf(".");
            } else if (board[i][j] == 1) {
                printf("X");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int size = rand() % MAX_SIZE + 1;
    for (int i = 0; i < size; i++) {
        add_site(rand() % MAX_SIZE, rand() % MAX_SIZE);
    }
    int count = 0;
    while (drops < MAX_DROPS) {
        percolate();
        display_board();
        printf("Drops: %d\n", drops);
        count++;
        if (count == 100) {
            break;
        }
    }
    return 0;
}