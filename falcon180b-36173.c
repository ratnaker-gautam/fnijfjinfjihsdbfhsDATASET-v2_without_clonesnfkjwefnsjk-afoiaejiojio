//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_THREADS 10
#define BUFFER_SIZE 1024

typedef struct {
    char *file1;
    char *file2;
    int thread_id;
    int fd1;
    int fd2;
    int finished;
} thread_data_t;

void *sync_files(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    ssize_t bytes_written;

    data->fd1 = open(data->file1, O_RDONLY);
    if (data->fd1 == -1) {
        perror("open");
        exit(1);
    }

    data->fd2 = open(data->file2, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (data->fd2 == -1) {
        perror("open");
        exit(1);
    }

    while ((bytes_read = read(data->fd1, buffer, BUFFER_SIZE)) > 0) {
        if (pthread_mutex_lock(&data->finished)!= 0) {
            perror("pthread_mutex_lock");
            exit(1);
        }
        bytes_written = write(data->fd2, buffer, bytes_read);
        if (bytes_written!= bytes_read) {
            perror("write");
            exit(1);
        }
        if (pthread_mutex_unlock(&data->finished)!= 0) {
            perror("pthread_mutex_unlock");
            exit(1);
        }
    }

    if (bytes_read == -1) {
        perror("read");
        exit(1);
    }

    close(data->fd1);
    close(data->fd2);
    return NULL;
}

int main(int argc, char **argv) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <file1> <file2>\n", argv[0]);
        return 1;
    }

    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int num_threads = 1;
    int i;

    for (i = 0; i < num_threads; i++) {
        data[i].file1 = argv[1];
        data[i].file2 = argv[2];
        data[i].thread_id = i;

        if (pthread_create(&threads[i], NULL, sync_files, (void *) &data[i])!= 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    for (i = 0; i < num_threads; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            perror("pthread_join");
            exit(1);
        }
    }

    return 0;
}