//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000
#define T 1000

int board[N][N];
int top[N][N];
int bot[N][N];

void init(void)
{
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            board[i][j] = 0;
            top[i][j] = -1;
            bot[i][j] = -1;
        }
    }
}

void percolate(int x, int y)
{
    int dx[4] = { 0, 1, 0, -1 };
    int dy[4] = { 1, 0, -1, 0 };
    int i, j;

    for (i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx >= 0 && nx < N && ny >= 0 && ny < N && board[nx][ny] == 0) {
            board[nx][ny] = 1;
            top[nx][ny] = y;
            bot[nx][ny] = y + 1;
        }
    }
}

void display(void)
{
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main(void)
{
    srand(time(NULL));
    init();

    int x, y;
    int count = 0;

    while (count < T) {
        int i = rand() % N;
        int j = rand() % N;

        if (top[i][j] == -1) {
            percolate(i, j);
            count++;
        }
    }

    printf("Percolation completed in %d steps.\n", count);
    display();

    return 0;
}