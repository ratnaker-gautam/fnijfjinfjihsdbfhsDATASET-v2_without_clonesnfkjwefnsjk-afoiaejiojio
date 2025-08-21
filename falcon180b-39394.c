//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 10
#define MAX_VALUE 6
#define NUM_DICE 1000

struct thread_data {
    int id;
    int value;
    int count;
};

void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int rolls = 0;
    int sum = 0;

    srand(time(NULL) + data->id);

    for (int i = 0; i < NUM_DICE; i++) {
        int result = rand() % MAX_VALUE + 1;
        sum += result;
        rolls++;
    }

    printf("Thread %d rolled %d dice with a total sum of %d\n", data->id, rolls, sum);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].value = i + 1;
        data[i].count = 0;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}