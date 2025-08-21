//Falcon2-11B DATASET v1.0 Category: System administration ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>

#define BUF_SIZE 1024
#define NTHREADS 4

void *worker(void *arg) {
    char buf[BUF_SIZE];
    int fd, pid, status;
    int rc;

    pid = fork();

    if (pid == 0) {
        fd = open("output.txt", O_CREAT | O_WRONLY | O_TRUNC, 0600);
        sprintf(buf, "Hello, world from child process %d\n", getpid());
        rc = write(fd, buf, strlen(buf));
        printf("Wrote %d bytes to file\n", rc);
        close(fd);
        exit(0);
    } else {
        while (1) {
            sprintf(buf, "Hello, world from parent process %d\n", getpid());
            rc = write(STDOUT_FILENO, buf, strlen(buf));
            if (rc < 0)
                perror("write");
            sleep(1);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NTHREADS];
    int i;

    for (i = 0; i < NTHREADS; i++) {
        pthread_create(&threads[i], NULL, worker, (void *) i);
    }

    for (i = 0; i < NTHREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}