//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PI 3.14159265358979323846

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    double r;
    double theta;
} Polar;

void *thread_func(void *arg) {
    int *data = (int *) arg;
    printf("Thread started with data %d\n", *data);
    sleep(1);
    printf("Thread finished with data %d\n", *data);
    return NULL;
}

int main() {
    pthread_t thread_id;
    int data = 42;
    int rc;

    rc = pthread_create(&thread_id, NULL, thread_func, &data);
    if (rc) {
        printf("Error: unable to create thread, %d\n", rc);
        exit(-1);
    }

    printf("Main thread waiting for thread to finish...\n");
    rc = pthread_join(thread_id, NULL);
    if (rc) {
        printf("Error: unable to join thread, %d\n", rc);
        exit(-1);
    }

    printf("Main thread finished.\n");
    return 0;
}