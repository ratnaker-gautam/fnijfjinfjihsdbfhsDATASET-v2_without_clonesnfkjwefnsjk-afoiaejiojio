//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3
#define TOP 0
#define BOTTOM 1

int main() {
    int board[ROWS][COLS] = {0};
    int drops = 0;
    int threshold = THRESHOLD;
    srand(time(NULL));
    int x, y;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }

    while (drops < DROPS) {
        x = rand() % ROWS;
        y = rand() % COLS;

        if (board[x][y] == 0) {
            board[x][y] = 1;
            drops++;
        }
    }

    printf("Percolation simulation started...\n");

    while (threshold > 0) {
        int count = 0;
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (board[i][j] == TOP) {
                    count++;
                }
            }
        }

        if (count == 0) {
            threshold--;
        }
    }

    printf("Total drops: %d\n", drops);
    printf("Threshold reached at %d drops remaining.\n", DROPS - drops);

    return 0;
}