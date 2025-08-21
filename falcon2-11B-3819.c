//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_board(int board[5][5]);
void game_of_life(int board[5][5]);

int main() {
    int board[5][5] = { {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0},
                          {0, 0, 0, 0, 0} };

    printf("Initial board:\n");
    print_board(board);

    game_of_life(board);

    printf("\nFinal board:\n");
    print_board(board);

    return 0;
}

void print_board(int board[5][5]) {
    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void game_of_life(int board[5][5]) {
    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            int live_neighbors = 0;
            if (i > 0) {
                live_neighbors += board[i - 1][j];
            }
            if (i < 4) {
                live_neighbors += board[i + 1][j];
            }
            if (j > 0) {
                live_neighbors += board[i][j - 1];
            }
            if (j < 4) {
                live_neighbors += board[i][j + 1];
            }
            if (board[i][j] == 1 && (live_neighbors < 2 || live_neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && live_neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}