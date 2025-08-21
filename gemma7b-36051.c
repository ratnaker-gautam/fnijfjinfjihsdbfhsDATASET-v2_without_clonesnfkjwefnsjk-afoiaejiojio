//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: rigorous
#include <stdlib.h>
#include <stdio.h>

#define DIM 20

#define UP 0
#define RIGHT 1
#define DOWN 2
#define LEFT 3

int main() {
    int **arr = (int **)malloc(DIM * sizeof(int *));
    for (int i = 0; i < DIM; i++) {
        arr[i] = (int *)malloc(DIM * sizeof(int));
    }

    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            arr[i][j] = 0;
        }
    }

    arr[10][10] = 1;
    arr[10][11] = 1;
    arr[11][10] = 1;
    arr[11][11] = 1;

    int x, y;
    printf("Enter the coordinates of the drop:");
    scanf("%d %d", &x, &y);

    percolation(arr, x, y);

    for (int i = 0; i < DIM; i++) {
        for (int j = 0; j < DIM; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }

    free(arr);
    return 0;
}

void percolation(int **arr, int x, int y) {
    arr[x][y] = 1;
    if (arr[x - 1][y] == 1) {
        arr[x - 1][y] = 1;
    }
    if (arr[x + 1][y] == 1) {
        arr[x + 1][y] = 1;
    }
    if (arr[x][y - 1] == 1) {
        arr[x][y - 1] = 1;
    }
    if (arr[x][y + 1] == 1) {
        arr[x][y + 1] = 1;
    }
}