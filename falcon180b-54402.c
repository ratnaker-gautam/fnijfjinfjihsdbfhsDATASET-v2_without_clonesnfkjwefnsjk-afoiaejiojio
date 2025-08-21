//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 10

typedef struct {
    int id;
    char name[20];
    int counter;
} thread_data;

void *thread_func(void *arg) {
    thread_data *data = (thread_data *) arg;
    char buffer[1024];
    int len;

    while (1) {
        sprintf(buffer, "Thread %d: %s\n", data->id, data->name);
        len = strlen(buffer);
        write(1, buffer, len);
        data->counter++;

        if (data->counter == 10000) {
            break;
        }
    }

    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];
    char input_buffer[MAX_SIZE];
    int num_threads;

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    srand(time(NULL));

    for (i = 0; i < num_threads; i++) {
        sprintf(data[i].name, "Thread %d", i);
        data[i].id = i;
        data[i].counter = 0;
    }

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}