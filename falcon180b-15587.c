//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_STACK_SIZE 1024*1024

typedef struct thread_data {
    char name[32];
    pthread_t thread_id;
    int stack_size;
} thread_data_t;

void *monitor_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    char cmd[64];
    FILE *fp;
    int i;

    sprintf(cmd, "ps -p %d -o vsz=", data->thread_id);
    fp = popen(cmd, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Failed to execute command '%s'\n", cmd);
        exit(1);
    }

    fscanf(fp, "%d", &i);
    pclose(fp);

    printf("Thread %s is using %d bytes of RAM.\n", data->name, i);

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    for (i = 0; i < MAX_THREADS; i++) {
        sprintf(data[i].name, "Thread %d", i+1);
        data[i].stack_size = MAX_STACK_SIZE;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, monitor_thread, &data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}