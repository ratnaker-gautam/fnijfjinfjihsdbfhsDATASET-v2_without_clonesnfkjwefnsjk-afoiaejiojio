//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define STACK_SIZE 1024*1024  // 1 MB

struct thread_data {
    int thread_id;
    int priority;
    int burst_time;
};

void *runner(void *param) {
    struct thread_data *data = (struct thread_data*) param;
    int i;

    for(i=0;i<data->burst_time;i++) {
        printf("Thread %d is running with priority %d\n", data->thread_id, data->priority);
        sleep(1);
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, j, sum=0;
    struct thread_data data[NUM_THREADS];

    srand(time(NULL));

    for(i=0;i<NUM_THREADS;i++) {
        data[i].thread_id = i+1;
        data[i].priority = rand()%10+1;
        data[i].burst_time = rand()%20+1;
        sum += data[i].burst_time;
    }

    printf("Total CPU bursts: %d\n", sum);

    for(i=0;i<NUM_THREADS;i++) {
        pthread_create(&threads[i], NULL, runner, (void*)&data[i]);
    }

    for(i=0;i<NUM_THREADS;i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}