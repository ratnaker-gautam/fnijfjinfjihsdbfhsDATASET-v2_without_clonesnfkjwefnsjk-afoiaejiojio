//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: recursive
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define SIZE 10
#define RED 'r'
#define GREEN 'g'

int count = 0;
void trafficFlow(int arr[SIZE][SIZE], int x, int y, char color) {
    int i, j;
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE)
        return;
    if (arr[x][y] == color) {
        count++;
        return;
    }
    else {
        arr[x][y] = color;
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                trafficFlow(arr, x + i, y + j, color);
            }
        }
    }
}

int main() {
    int i, j;
    char color;
    int arr[SIZE][SIZE] = { {0} };
    srand(time(0));
    color = RED;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            arr[i][j] = color;
        }
    }
    printf("Traffic Flow Simulation\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (arr[i][j] == RED) {
                printf("R");
            }
            else if (arr[i][j] == GREEN) {
                printf("G");
            }
            else {
                printf(" ");
            }
        }
        printf("\n");
    }
    trafficFlow(arr, 0, 0, RED);
    printf("\nTotal number of red lights: %d\n", count);
    return 0;
}