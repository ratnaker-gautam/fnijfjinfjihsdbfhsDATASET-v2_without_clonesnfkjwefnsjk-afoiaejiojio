//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 100

void init(int arr[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            arr[i][j] = 0;
        }
    }
}

void print(int arr[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (arr[i][j] == 1)
                printf("*");
            else
                printf(" ");
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE)
        return 1;
    else
        return 0;
}

int countAdj(int arr[SIZE][SIZE], int x, int y) {
    int count = 0;
    if (arr[x - 1][y] == 1)
        count++;
    if (arr[x + 1][y] == 1)
        count++;
    if (arr[x][y - 1] == 1)
        count++;
    if (arr[x][y + 1] == 1)
        count++;
    return count;
}

int percolate(int arr[SIZE][SIZE]) {
    int x, y;
    srand(time(NULL));
    for (int i = 0; i < 500; i++) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if (arr[x][y] == 0 && countAdj(arr, x, y) == 1) {
            arr[x][y] = 1;
        }
    }
    return 1;
}

int main() {
    int arr[SIZE][SIZE];
    init(arr);
    percolate(arr);
    print(arr);
    return 0;
}