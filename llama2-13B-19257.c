//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SORRY_NOT_SORRY 100000

int main() {
    int i, j, k, l;
    int arr[SORRY_NOT_SORRY];
    int max_arr = 0;
    int min_arr = 100000;

    srand(time(NULL));

    for (i = 0; i < SORRY_NOT_SORRY; i++) {
        arr[i] = rand() % 10000;
        if (arr[i] > max_arr) {
            max_arr = arr[i];
        }
        if (arr[i] < min_arr) {
            min_arr = arr[i];
        }
    }

    for (i = 0; i < SORRY_NOT_SORRY; i++) {
        for (j = i + 1; j < SORRY_NOT_SORRY; j++) {
            if (arr[i] > arr[j]) {
                k = arr[i];
                arr[i] = arr[j];
                arr[j] = k;
            }
        }
    }

    for (i = 0; i < SORRY_NOT_SORRY; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    for (i = 0; i < SORRY_NOT_SORRY; i++) {
        if (arr[i] == max_arr) {
            printf("Max: %d\n", max_arr);
            break;
        }
    }

    for (i = 0; i < SORRY_NOT_SORRY; i++) {
        if (arr[i] == min_arr) {
            printf("Min: %d\n", min_arr);
            break;
        }
    }

    return 0;
}