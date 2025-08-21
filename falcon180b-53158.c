//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define MAX_BUF_SIZE 1024
#define NUM_THREADS 4

typedef struct {
    char path[MAX_BUF_SIZE];
    int fd;
    off_t file_size;
    int is_file;
    sem_t mutex;
    sem_t done;
} FileInfo;

void *thread_func(void *arg) {
    FileInfo *file_info = (FileInfo *) arg;
    char buf[MAX_BUF_SIZE];
    int bytes_read;

    if (file_info->is_file) {
        lseek(file_info->fd, 0, SEEK_SET);
        while ((bytes_read = read(file_info->fd, buf, MAX_BUF_SIZE)) > 0) {
            sem_wait(&file_info->mutex);
            write(1, buf, bytes_read);
            sem_post(&file_info->mutex);
        }
    } else {
        while ((bytes_read = read(file_info->fd, buf, MAX_BUF_SIZE)) > 0) {
            sem_wait(&file_info->mutex);
            write(1, buf, bytes_read);
            sem_post(&file_info->mutex);
        }
    }

    sem_post(&file_info->done);
    return NULL;
}

int main(int argc, char *argv[]) {
    int i;
    pthread_t threads[NUM_THREADS];
    FileInfo files[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        files[i].is_file = 1;
        sem_init(&files[i].mutex, 0, 1);
        sem_init(&files[i].done, 0, 0);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &files[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}