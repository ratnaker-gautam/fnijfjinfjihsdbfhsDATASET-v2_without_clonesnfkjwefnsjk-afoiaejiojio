//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_THREADS 10

struct thread_data {
    int id;
};

void *thread_func(void *arg) {
    struct thread_data *data = arg;
    int id = data->id;

    while (1) {
        printf("Thread %d is running...\n", id);
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];
    int i, ret;

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        ret = pthread_create(&threads[i], NULL, thread_func, &data[i]);
        if (ret!= 0) {
            printf("Error: unable to create thread, %d\n", ret);
            exit(-1);
        }
    }

    while (1) {
        printf("CPU Usage Monitor:\n");
        system("top -bn1 | grep \"Cpu(s)\"");
        sleep(10);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        ret = pthread_join(threads[i], NULL);
        if (ret!= 0) {
            printf("Error: unable to join thread, %d\n", ret);
            exit(-1);
        }
    }

    return 0;
}