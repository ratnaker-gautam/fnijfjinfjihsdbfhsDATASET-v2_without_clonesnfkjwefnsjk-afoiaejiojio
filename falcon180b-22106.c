//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define TRUE   1
#define FALSE  0
#define NUM_THREADS 10

int counter = 0;
int sum = 0;

struct thread_data {
    int id;
    int priority;
};

void *runner(void *param) {
    struct thread_data *data = param;
    int id = data->id;
    int priority = data->priority;

    printf("Thread %d with priority %d started\n", id, priority);

    for (int i = 0; i < 100000; i++) {
        sum += i;
    }

    printf("Thread %d with priority %d finished\n", id, priority);
    pthread_exit(NULL);
}

int compare(const void *p1, const void *p2) {
    struct thread_data *data1 = (struct thread_data *)p1;
    struct thread_data *data2 = (struct thread_data *)p2;

    if (data1->priority > data2->priority) {
        return 1;
    } else if (data1->priority < data2->priority) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].priority = rand() % 100;
    }

    qsort(data, NUM_THREADS, sizeof(struct thread_data), compare);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("The sum is: %d\n", sum);

    return 0;
}