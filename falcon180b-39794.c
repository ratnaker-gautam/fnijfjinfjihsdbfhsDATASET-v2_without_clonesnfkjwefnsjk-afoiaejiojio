//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define MAX_THREADS 10
#define MAX_NUMBERS 100

int numbers[MAX_THREADS][MAX_NUMBERS];
int thread_id[MAX_THREADS];
int start_num[MAX_THREADS];
int end_num[MAX_THREADS];

void *generate_numbers(void *arg) {
    int thread_num = *(int *) arg;
    int i;

    for (i = start_num[thread_num]; i <= end_num[thread_num]; i++) {
        numbers[thread_num][i] = i;
    }

    pthread_exit(0);
}

void print_numbers() {
    int i, j;

    for (i = 0; i < MAX_THREADS; i++) {
        for (j = 0; j < MAX_NUMBERS; j++) {
            printf("%d ", numbers[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    int thread_count = 0;
    struct timespec sleep_time;
    int max_numbers = MAX_NUMBERS / MAX_THREADS;

    srand(time(NULL));

    for (i = 0; i < MAX_THREADS; i++) {
        start_num[i] = i * max_numbers;
        end_num[i] = (i + 1) * max_numbers - 1;
        thread_id[i] = i;
        pthread_create(&threads[i], NULL, generate_numbers, &thread_id[i]);
        thread_count++;
    }

    for (i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    sleep_time.tv_sec = 0;
    sleep_time.tv_nsec = 500000000; // 0.5 seconds
    nanosleep(&sleep_time, NULL);

    print_numbers();

    return 0;
}