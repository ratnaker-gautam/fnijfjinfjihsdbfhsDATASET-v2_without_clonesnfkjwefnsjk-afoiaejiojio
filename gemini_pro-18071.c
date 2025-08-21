//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: irregular
#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_THREADS 8

struct thread_info {
    int thread_id;
    int sum;
};

void *thread_main(void *arg)
{
    struct thread_info *info = arg;
    int i;

    for (i = 0; i < 1000000; i++) {
        info->sum += i;
    }

    return arg;
}

int main(void)
{
    pthread_t threads[NUM_THREADS];
    struct thread_info infos[NUM_THREADS];
    int i;

    for (i = 0; i < NUM_THREADS; i++) {
        infos[i].thread_id = i;
        infos[i].sum = 0;
        if (pthread_create(&threads[i], NULL, thread_main, &infos[i]) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            exit(1);
        }
    }

    int total_sum = 0;
    for (i = 0; i < NUM_THREADS; i++) {
        total_sum += infos[i].sum;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}