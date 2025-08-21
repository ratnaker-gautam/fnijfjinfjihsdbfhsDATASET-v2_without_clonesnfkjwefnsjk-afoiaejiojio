//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define R 0
#define G 1
#define B 2
#define W 3
#define Y 4
#define P 5
#define O 6
#define U 7
#define I 8
#define A 9
#define E 10
#define S 11
#define D 12
#define F 13
#define G2 14
#define H 15
#define J 16
#define K 17
#define L 18
#define Z 19
#define X 20
#define C 21
#define V 22
#define B2 23
#define N 24
#define M 25

#define COUNT 26

int main() {
    srand(time(NULL));
    int arr[COUNT] = {0};
    for (int i = 0; i < COUNT; i++) {
        arr[i] = rand() % 6 + 1;
    }
    for (int i = 0; i < COUNT; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    for (int i = 0; i < COUNT; i++) {
        switch (arr[i]) {
            case 1:
                printf("R ");
                break;
            case 2:
                printf("G ");
                break;
            case 3:
                printf("B ");
                break;
            case 4:
                printf("W ");
                break;
            case 5:
                printf("Y ");
                break;
            default:
                printf("%d ", arr[i]);
        }
    }
    return 0;
}