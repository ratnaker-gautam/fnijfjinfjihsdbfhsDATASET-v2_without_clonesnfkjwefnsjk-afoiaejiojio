//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5

int main() {
    int board[NUM_ROWS][NUM_COLS];
    int i, j;

    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            board[i][j] = rand() % 75;
        }
    }

    printf("Bingo Board:\n");
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    srand(time(0));
    int draw[NUM_COLS];
    int draw_count = 0;

    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            if (rand() % 2 == 0) {
                draw[j] = board[i][j];
            }
        }

        int num = 0;
        for (j = 0; j < NUM_COLS; j++) {
            if (draw[j] == 0) {
                num++;
            }
        }

        if (num == 5) {
            printf("Bingo!\n");
            break;
        }

        for (j = 0; j < NUM_COLS; j++) {
            board[i][j] = draw[j];
            draw_count++;
        }
    }

    if (draw_count < NUM_ROWS) {
        printf("No Bingo\n");
    }

    return 0;
}