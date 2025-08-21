//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define PRIORITY_MAX 10
#define PRIORITY_MIN 1
#define TIME_QUANTUM 2

struct thread {
    int id;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void *runner(void *arg) {
    struct thread *t = (struct thread *) arg;
    int i;

    for (i = 0; i < t->burst_time; i++) {
        printf("Thread %d is running\n", t->id);
        sleep(TIME_QUANTUM);
    }

    return NULL;
}

int compare(const void *a, const void *b) {
    struct thread *t1 = (struct thread *) a;
    struct thread *t2 = (struct thread *) b;

    if (t1->priority > t2->priority) {
        return -1;
    } else if (t1->priority < t2->priority) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    struct thread threads_data[NUM_THREADS];

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        threads_data[i].id = i + 1;
        threads_data[i].priority = rand() % (PRIORITY_MAX - PRIORITY_MIN + 1) + PRIORITY_MIN;
        threads_data[i].burst_time = rand() % 10 + 1;
    }

    qsort(threads_data, NUM_THREADS, sizeof(struct thread), compare);

    for (i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d has priority %d, burst time %d\n", threads_data[i].id, threads_data[i].priority, threads_data[i].burst_time);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &threads_data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}