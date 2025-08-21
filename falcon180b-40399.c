//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define MAX_NUM 1000000
#define MAX_ITER 5000
#define MAX_THREADS 8

bool is_prime(int num) {
    int i;
    for(i = 2; i < sqrt(num); i++) {
        if(num % i == 0) {
            return false;
        }
    }
    return true;
}

void *prime_thread(void *arg) {
    int start = *(int *) arg;
    int end = start + MAX_NUM / MAX_THREADS;
    int count = 0;
    int num;

    srand(time(NULL) + start);

    while(count < MAX_ITER) {
        num = rand() % (end - start) + start;
        if(is_prime(num)) {
            printf("%d is prime\n", num);
            count++;
        }
    }

    pthread_exit(NULL);
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    int num_threads = 0;
    int start_num;

    srand(time(NULL));

    for(i = 0; i < MAX_THREADS; i++) {
        if(pthread_create(&threads[i], NULL, prime_thread, (void *) i)!= 0) {
            printf("Error creating thread\n");
            exit(1);
        }
        num_threads++;
    }

    for(i = 0; i < num_threads; i++) {
        if(pthread_join(threads[i], NULL)!= 0) {
            printf("Error joining thread\n");
            exit(1);
        }
    }

    return 0;
}