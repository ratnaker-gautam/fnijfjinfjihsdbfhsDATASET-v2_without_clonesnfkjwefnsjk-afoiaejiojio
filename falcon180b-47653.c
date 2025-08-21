//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000

int main() {
    int i, j, n, m, sum = 0;
    double pi = 0.0;
    double x, y, distance;
    int count = 0;

    srand(time(NULL));
    n = rand() % MAX_SIZE + 1;
    int *arr = (int *)malloc(n * sizeof(int));
    for (i = 0; i < n; i++) {
        arr[i] = rand() % MAX_SIZE;
    }

    printf("Random array of size %d:\n", n);
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    m = n / 2;
    for (i = 0; i < m; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    printf("Sorted array in descending order:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);

    for (i = 0; i < 1000000; i++) {
        x = (double)rand() / RAND_MAX;
        y = (double)rand() / RAND_MAX;
        distance = sqrt(pow(x - 0.5, 2) + pow(y - 0.5, 2));
        if (distance <= 0.5) {
            count++;
        }
    }

    pi = 4.0 * count / 1000000.0;

    printf("Estimated value of pi: %.6f\n", pi);

    return 0;
}