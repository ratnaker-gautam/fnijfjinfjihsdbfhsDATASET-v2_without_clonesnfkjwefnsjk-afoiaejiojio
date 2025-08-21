//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUM 1000000
#define MAX_THREADS 100

long long int primes[MAX_NUM];

void init_primes() {
    int i, j;
    for (i = 2; i <= MAX_NUM; i++) {
        primes[i] = 1;
    }
    for (i = 2; i * i <= MAX_NUM; i++) {
        if (primes[i] == 1) {
            for (j = i * i; j <= MAX_NUM; j += i) {
                primes[j] = 0;
            }
        }
    }
}

void *thread_sum_primes(void *arg) {
    int start, end, sum = 0;
    start = (int) arg;
    end = start + MAX_NUM / MAX_THREADS;
    for (int i = start; i < end; i++) {
        if (primes[i] == 1) {
            sum += i;
        }
    }
    pthread_exit((void *) sum);
}

int main() {
    int i, num_threads, max_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    long long int results[MAX_THREADS];

    srand(time(NULL));
    init_primes();

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    if (num_threads > max_threads) {
        printf("Error: Maximum number of threads is %d\n", max_threads);
        exit(1);
    }

    for (i = 0; i < num_threads; i++) {
        int start = i * MAX_NUM / num_threads;
        int end = (i == num_threads - 1)? MAX_NUM - 1 : (i + 1) * MAX_NUM / num_threads - 1;
        pthread_create(&threads[i], NULL, thread_sum_primes, (void *) start);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], (void **) &results[i]);
        printf("Thread %d found %lld prime numbers\n", i + 1, results[i]);
    }

    return 0;
}