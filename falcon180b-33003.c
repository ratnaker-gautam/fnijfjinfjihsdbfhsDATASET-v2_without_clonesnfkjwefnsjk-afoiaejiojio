//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 10000000
#define MAX_THREADS 4

typedef struct {
    int id;
    char *name;
    int (*func)(void *arg);
    void *arg;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    data->func(data->arg);
    pthread_exit(NULL);
}

int main() {
    int i, j, num_threads = 1;
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        int value = rand() % 100;
        char buffer[10];
        snprintf(buffer, sizeof(buffer), "%d", value);
        strcat(buffer, "\n");
        write(1, buffer, strlen(buffer));
    }

    for (i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].name = "thread";
        data[i].func = &thread_func;
        data[i].arg = &data[i];
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}