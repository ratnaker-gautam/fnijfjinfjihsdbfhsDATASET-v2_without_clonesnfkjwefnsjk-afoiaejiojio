//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define HEIGHT 20
#define WIDTH 80

int board[HEIGHT][WIDTH];

void init_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation() {
    int i, j;
    int count;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            count = 0;
            if (i > 0 && board[i - 1][j] == 1)
                count++;
            if (i < HEIGHT - 1 && board[i + 1][j] == 1)
                count++;
            if (j > 0 && board[i][j - 1] == 1)
                count++;
            if (j < WIDTH - 1 && board[i][j + 1] == 1)
                count++;

            if (board[i][j] == 1 && count < 2)
                board[i][j] = 0;
            else if (board[i][j] == 0 && count > 3)
                board[i][j] = 1;
        }
    }
}

int main() {
    int i, j;

    init_board();

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("Enter 1 for live cell and 0 for dead cell: ");
            scanf("%d", &board[i][j]);
        }
    }

    int generations;

    printf("Enter number of generations to simulate: ");
    scanf("%d", &generations);

    for (i = 0; i < generations; i++) {
        print_board();
        next_generation();
    }

    return 0;
}