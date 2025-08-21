//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_DATA_SIZE 10000

typedef struct {
    int id;
    char name[20];
    int steps;
    int calories;
    time_t timestamp;
} data_t;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
data_t data[MAX_DATA_SIZE];
int data_count = 0;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    char thread_name[20] = {0};
    sprintf(thread_name, "Thread %d", thread_id);
    pthread_setname_np(pthread_self(), thread_name);

    while (1) {
        pthread_mutex_lock(&mutex);
        if (data_count >= MAX_DATA_SIZE) {
            pthread_mutex_unlock(&mutex);
            break;
        }

        data_t *new_data = &data[data_count];
        new_data->id = thread_id;
        new_data->steps = rand() % 10000;
        new_data->calories = rand() % 1000;
        new_data->timestamp = time(NULL);
        data_count++;

        pthread_mutex_unlock(&mutex);

        sleep(1);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread_func, (void *) &i);
    }

    while (1) {
        pthread_mutex_lock(&mutex);
        if (data_count > 0) {
            data_t *last_data = &data[data_count - 1];
            printf("Thread %d: %s steps, %d calories at %s\n", last_data->id, last_data->steps == 0? "No" : "", last_data->calories, ctime(&last_data->timestamp));
        }
        pthread_mutex_unlock(&mutex);

        sleep(1);
    }

    return 0;
}