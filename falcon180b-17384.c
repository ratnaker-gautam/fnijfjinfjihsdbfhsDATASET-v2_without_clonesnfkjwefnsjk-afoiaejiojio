//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct cell {
    int x;
    int y;
    int state;
};

void init_board(struct cell board[][10], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            board[i][j].x = i;
            board[i][j].y = j;
            board[i][j].state = rand() % 2;
        }
    }
}

void print_board(struct cell board[][10], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (board[i][j].state == 0) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

void update_board(struct cell board[][10], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            int count = 0;
            if (board[i][j].state == 1) {
                count += board[(i-1)%size][j].state + board[(i+1)%size][j].state + board[i][(j-1)%size].state + board[i][(j+1)%size].state;
            }
            if (board[i][j].state == 0 && count == 3) {
                board[i][j].state = 1;
            } else if (board[i][j].state == 1 && (count < 2 || count > 3)) {
                board[i][j].state = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int size = 10;
    struct cell board[size][size];
    init_board(board, size);
    while (1) {
        system("clear");
        print_board(board, size);
        update_board(board, size);
        usleep(100000);
    }
    return 0;
}