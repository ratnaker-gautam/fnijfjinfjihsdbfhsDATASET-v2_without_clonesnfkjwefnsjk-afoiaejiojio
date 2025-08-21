//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 4

int arr[MAX_SIZE];
int res[MAX_THREADS];
int sum = 0;

void *runner(void *param) {
    int start = *(int *) param;
    int end = start + MAX_SIZE / MAX_THREADS;
    for (int i = start; i < end; i++) {
        res[*(int *) param] += arr[i];
    }
    return NULL;
}

int main() {
    int i, n, m, k;
    double t;

    printf("Enter the array size: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    printf("Enter the number of threads: ");
    scanf("%d", &m);

    pthread_t threads[m];

    for (i = 0; i < m; i++) {
        res[i] = 0;
        pthread_create(&threads[i], NULL, runner, &i);
    }

    for (i = 0; i < m; i++) {
        pthread_join(threads[i], NULL);
    }

    sum = res[0];
    for (i = 1; i < m; i++) {
        sum += res[i];
    }

    t = (double) sum / n;

    printf("Sum of array elements: %d\n", sum);
    printf("Average of array elements: %.2f\n", t);

    return 0;
}