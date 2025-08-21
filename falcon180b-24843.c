//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_N 100000
#define MAX_THREADS 8

int n, num_threads;
int *a, *b, *c;
pthread_t threads[MAX_THREADS];

void *runner(void *param) {
    int id = *(int *) param;
    int start = id * n / num_threads;
    int end = (id == num_threads - 1)? n : (id + 1) * n / num_threads;

    for (int i = start; i < end; i++) {
        c[i] = a[i] + b[i];
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    a = (int *) malloc(n * sizeof(int));
    b = (int *) malloc(n * sizeof(int));
    c = (int *) malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        a[i] = rand() % 100;
        b[i] = rand() % 100;
    }

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    num_threads = num_threads > 0? num_threads : 1;
    num_threads = num_threads > MAX_THREADS? MAX_THREADS : num_threads;

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, runner, &i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < n; i++) {
        printf("%d ", c[i]);
    }

    printf("\n");

    return 0;
}