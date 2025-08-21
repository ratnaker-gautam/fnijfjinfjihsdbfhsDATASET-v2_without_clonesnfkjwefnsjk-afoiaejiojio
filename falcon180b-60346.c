//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 25

int main() {

    int i, j, k, l, m, n, o;
    int count = 0;
    int random;
    int arr[SIZE][SIZE];

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            random = rand() % 2;
            if (random == 0) {
                arr[i][j] = 0;
            } else {
                arr[i][j] = 1;
            }
        }
    }

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (arr[i][j] == 0) {
                for (k = 0; k < SIZE; k++) {
                    for (l = 0; l < SIZE; l++) {
                        if (arr[k][l] == 0) {
                            for (m = 0; m < SIZE; m++) {
                                for (n = 0; n < SIZE; n++) {
                                    if (arr[m][n] == 0) {
                                        for (o = 0; o < SIZE; o++) {
                                            if (arr[m][o] == 0 && arr[n][o] == 0) {
                                                count++;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    printf("There are %d 0's in the array.\n", count);

    return 0;
}