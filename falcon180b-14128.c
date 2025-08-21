//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: multi-threaded
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/sysinfo.h>

#define NUM_THREADS 5
#define STACK_SIZE (1024 * 1024)

struct thread_data {
    int tid;
};

void *monitor_ram_usage(void *arg) {
    struct thread_data *data = arg;
    int tid = data->tid;

    while (1) {
        struct sysinfo info;
        if (sysinfo(&info) == -1) {
            perror("sysinfo");
            exit(EXIT_FAILURE);
        }

        printf("Thread %d: Total RAM: %ld MB, Free RAM: %ld MB\n", tid, info.totalram / (1024 * 1024), info.freeram / (1024 * 1024));
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].tid = i + 1;
        if (pthread_create(&threads[i], NULL, monitor_ram_usage, &data[i])!= 0) {
            printf("Error creating thread %d\n", i + 1);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            printf("Error joining thread %d\n", i + 1);
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}