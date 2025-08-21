//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define TRUE 1
#define FALSE 0

int board[SIZE][SIZE];
int n;
int num_filled;

void init_board() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = FALSE;
        }
    }
}

void draw_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == TRUE) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void check_neighbors(int i, int j) {
    if (i > 0 && board[i-1][j] == TRUE) {
        board[i][j] = TRUE;
        num_filled++;
    }
    if (j > 0 && board[i][j-1] == TRUE) {
        board[i][j] = TRUE;
        num_filled++;
    }
    if (i < SIZE-1 && board[i+1][j] == TRUE) {
        board[i][j] = TRUE;
        num_filled++;
    }
    if (j < SIZE-1 && board[i][j+1] == TRUE) {
        board[i][j] = TRUE;
        num_filled++;
    }
}

int main() {
    init_board();
    printf("Enter the number of sites to be filled:\n");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y] == TRUE);
        board[x][y] = TRUE;
        num_filled++;
    }
    printf("The initial state of the system:\n");
    draw_board();
    printf("The number of sites filled is %d\n", n);
    printf("The number of sites percolated is %d\n", num_filled);
    return 0;
}