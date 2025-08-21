//Falcon-180B DATASET v1.0 Category: Error handling ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>

#define MAX_THREADS 10
#define MAX_ERRORS 100

int errors[MAX_ERRORS];
int error_count = 0;

void *thread_func(void *arg) {
    int thread_id = (int) arg;
    char buffer[1024];

    while (1) {
        sprintf(buffer, "Thread %d is running\n", thread_id);
        write(1, buffer, strlen(buffer));
        sleep(1);
    }

    return NULL;
}

void handle_error(int err) {
    if (error_count >= MAX_ERRORS) {
        fprintf(stderr, "Error: Too many errors\n");
        exit(1);
    }

    errors[error_count++] = err;
    fprintf(stderr, "Error %d: %s\n", err, strerror(err));
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i;

    for (i = 0; i < MAX_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, thread_func, (void *) i)!= 0) {
            handle_error(errno);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            handle_error(errno);
        }
    }

    fprintf(stdout, "All threads have exited\n");

    return 0;
}