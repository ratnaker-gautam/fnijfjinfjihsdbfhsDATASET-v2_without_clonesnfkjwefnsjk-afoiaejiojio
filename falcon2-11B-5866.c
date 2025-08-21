//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

int main()
{
    int board[8][8] = {
        {1,1,1,1,1,1,1,1},
        {1,0,1,1,0,1,1,1},
        {1,1,0,0,0,0,0,1},
        {1,1,0,1,1,0,1,1},
        {1,1,0,1,1,0,1,1},
        {1,1,0,1,1,0,1,1},
        {1,1,0,1,1,0,1,1},
        {1,1,1,1,1,1,1,1}
    };
    int num_rows = 8;
    int num_cols = 8;
    int neighbors[8][8] = {
        {1,1,1,1,1,1,1,1},
        {1,0,1,1,0,1,1,1},
        {1,1,0,0,0,0,0,1},
        {1,1,0,1,1,0,1,1},
        {1,1,0,1,1,0,1,1},
        {1,1,0,1,1,0,1,1},
        {1,1,0,1,1,0,1,1},
        {1,1,1,1,1,1,1,1}
    };
    srand(time(NULL));

    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            if (board[i][j] == 1) {
                int num_live_neighbors = 0;
                for (int k = -1; k < 2; k++) {
                    for (int l = -1; l < 2; l++) {
                        if (k == 0 && l == 0) continue;
                        if (i + k < 0 || i + k >= num_rows || j + l < 0 || j + l >= num_cols) continue;
                        if (board[i + k][j + l] == 1) num_live_neighbors++;
                    }
                }
                if (num_live_neighbors < 2 || num_live_neighbors > 3) {
                    board[i][j] = 0;
                } else {
                    board[i][j] = 1;
                }
            }
        }
    }
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            if (board[i][j] == 1) printf("o");
            else printf(" ");
        }
        printf("\n");
    }
    return 0;
}