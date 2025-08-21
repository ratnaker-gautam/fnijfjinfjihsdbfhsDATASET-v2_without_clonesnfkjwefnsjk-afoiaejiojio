//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void init(int arr[][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            arr[i][j] = rand() % 2;
        }
    }
}

void print(int arr[][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

void count(int arr[][SIZE], int countArr[][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            countArr[i][j] = 0;
        }
    }
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(arr[i][j] == 1) {
                countArr[i][j] = 1;
            }
        }
    }
}

void evolve(int arr[][SIZE], int countArr[][SIZE]) {
    int tempArr[SIZE][SIZE];
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            int count = 0;
            if(i > 0) {
                count += countArr[i-1][j];
            }
            if(j > 0) {
                count += countArr[i][j-1];
            }
            if(i < SIZE-1) {
                count += countArr[i+1][j];
            }
            if(j < SIZE-1) {
                count += countArr[i][j+1];
            }
            if(arr[i][j] == 1 && count == 2 || count == 3) {
                tempArr[i][j] = 1;
            } else {
                tempArr[i][j] = 0;
            }
        }
    }
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            arr[i][j] = tempArr[i][j];
        }
    }
}

int main() {
    int arr[SIZE][SIZE];
    init(arr);
    print(arr);
    int countArr[SIZE][SIZE];
    count(arr, countArr);
    evolve(arr, countArr);
    print(arr);
    return 0;
}