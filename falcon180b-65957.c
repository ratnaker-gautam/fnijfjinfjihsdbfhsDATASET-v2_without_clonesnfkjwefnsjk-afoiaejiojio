//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 10000000 // maximum number to check for prime
#define MAX_THREADS 4 // maximum number of threads to use

// function to check if a number is prime
int is_prime(int num) {
    if (num < 2) {
        return 0; // 0 and 1 are not prime
    }
    for (int i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return 0; // found a factor, not prime
        }
    }
    return 1; // no factors found, is prime
}

void generate_primes(int start_num, int end_num, int thread_id) {
    int count = 0;
    int num = start_num;
    while (num <= end_num) {
        if (is_prime(num)) {
            printf("Thread %d found prime number: %d\n", thread_id, num);
            count++;
        }
        num++;
    }
    printf("Thread %d found %d prime numbers\n", thread_id, count);
}

int main() {
    int num_threads = 1;
    if (MAX_THREADS <= 1) {
        num_threads = 1;
    } else if (MAX_NUM % MAX_THREADS == 0) {
        num_threads = MAX_THREADS;
    } else {
        num_threads = MAX_NUM / MAX_THREADS + 1;
    }
    pthread_t threads[num_threads];
    int start_nums[num_threads];
    int end_nums[num_threads];

    // divide the number range into equal parts for each thread
    int range = MAX_NUM / num_threads;
    for (int i = 0; i < num_threads - 1; i++) {
        start_nums[i] = i * range;
        end_nums[i] = (i + 1) * range - 1;
    }
    start_nums[num_threads - 1] = num_threads * range - MAX_NUM + 1;
    end_nums[num_threads - 1] = MAX_NUM;

    // create threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, generate_primes, (void *)&start_nums[i]);
        pthread_join(threads[i], NULL);
    }

    return 0;
}