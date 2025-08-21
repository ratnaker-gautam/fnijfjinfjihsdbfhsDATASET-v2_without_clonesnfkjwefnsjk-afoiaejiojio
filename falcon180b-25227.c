//Falcon-180B DATASET v1.0 Category: File handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>

#define NUM_THREADS 5
#define BUF_SIZE 1024

int fd;
char filename[20] = "example.txt";

void *thread_func(void *arg) {
    int id = *(int *)arg;
    char buffer[BUF_SIZE];

    sprintf(buffer, "Thread %d writing to file...\n", id);
    write(fd, buffer, strlen(buffer));

    for (int i = 0; i < 10; i++) {
        sprintf(buffer, "Thread %d wrote %d times to file...\n", id, i+1);
        write(fd, buffer, strlen(buffer));
        usleep(100000);
    }

    pthread_exit(0);
}

int main() {
    int thread_ids[NUM_THREADS];
    pthread_t threads[NUM_THREADS];

    fd = open(filename, O_CREAT | O_WRONLY, 0644);

    if (fd == -1) {
        printf("Error creating file\n");
        exit(1);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i+1;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    close(fd);

    return 0;
}