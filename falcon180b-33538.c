//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <errno.h>
#include <string.h>
#include <pthread.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_RESPONSE_LENGTH 1000
#define NUM_THREADS 10

typedef struct {
    int id;
    char name[20];
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    char command[MAX_COMMAND_LENGTH];
    char response[MAX_RESPONSE_LENGTH];
    int fd = open("/dev/shm/ipc_channel", O_RDWR);

    if (fd == -1) {
        perror("Error opening IPC channel");
        exit(1);
    }

    while (1) {
        memset(command, 0, MAX_COMMAND_LENGTH);
        memset(response, 0, MAX_RESPONSE_LENGTH);

        sprintf(command, "Thread %d requesting data\n", data->id);
        write(fd, command, strlen(command));

        read(fd, response, MAX_RESPONSE_LENGTH);

        printf("Thread %d received response: %s\n", data->id, response);

        sleep(1);
    }

    close(fd);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        sprintf(data[i].name, "Thread %d", i + 1);
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}