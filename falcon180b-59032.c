//Falcon-180B DATASET v1.0 Category: System administration ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define NUM_THREADS 5

void *thread_func(void *arg);

int main(int argc, char **argv) {
    pthread_t threads[NUM_THREADS];
    int i, ret;

    for (i = 0; i < NUM_THREADS; i++) {
        ret = pthread_create(&threads[i], NULL, thread_func, (void *)i);
        if (ret!= 0) {
            printf("Failed to create thread %d\n", i);
            return 1;
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *thread_func(void *arg) {
    int tid = (int)arg;
    char filename[10] = "file";
    int fd;
    char c;

    sprintf(filename, "file%d", tid);
    fd = open(filename, O_CREAT | O_RDWR, 0666);
    if (fd == -1) {
        printf("Failed to create file %s\n", filename);
        return NULL;
    }

    while (1) {
        read(fd, &c, 1);
        if (c == 'q') {
            break;
        }
        write(fd, &c, 1);
    }

    close(fd);
    return NULL;
}