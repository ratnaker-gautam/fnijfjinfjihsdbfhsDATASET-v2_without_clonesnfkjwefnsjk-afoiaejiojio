//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 5

struct thread_data {
    int id;
    int *result;
};

void *runner(void *data) {
    struct thread_data *tdata = data;
    int id = tdata->id;
    int *result = tdata->result;

    printf("Thread %d started.\n", id);

    int local_result = 0;
    for(int i = 0; i < 1000000; i++) {
        local_result += i;
    }

    *result = local_result;

    printf("Thread %d finished with result %d.\n", id, local_result);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int results[NUM_THREADS];
    struct thread_data thread_data[NUM_THREADS];

    srand(time(NULL));

    for(int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].id = i;
        thread_data[i].result = &results[i];
        pthread_create(&threads[i], NULL, runner, &thread_data[i]);
    }

    for(int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total result: %d\n", results[0]);
    return 0;
}