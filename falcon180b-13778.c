//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_ROWS 10
#define MAX_COLS 10
#define EMPTY '0'
#define CAR '1'
#define RED_LIGHT '2'
#define GREEN_LIGHT '3'

int generateRandomMap(char map[][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            map[i][j] = EMPTY;
        }
    }
    int numCars = rand() % 10 + 1;
    int numLights = rand() % 5 + 1;
    int carCount = 0;
    int lightCount = 0;
    while (carCount < numCars) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        if (map[row][col] == EMPTY) {
            map[row][col] = CAR;
            carCount++;
        }
    }
    while (lightCount < numLights) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        if (map[row][col] == EMPTY) {
            map[row][col] = RED_LIGHT;
            lightCount++;
        }
    }
    return 0;
}

void printMap(char map[][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char map[MAX_ROWS][MAX_COLS];
    generateRandomMap(map);
    printMap(map);
    return 0;
}