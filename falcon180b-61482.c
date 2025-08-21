//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define STACK_SIZE 1024*1024

void *thread_function(void *param);

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    int i;

    for(i=0; i<NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_function, (void *)i);
        if(rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for(i=0; i<NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if(rc) {
            printf("Error: unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("All threads have been executed.\n");
    return 0;
}

void *thread_function(void *param) {
    int id = (int)param;
    char name[10];
    sprintf(name, "Thread %d", id);

    printf("Thread %d is starting.\n", id);
    sleep(1);

    pthread_setname_np(pthread_self(), name);

    printf("Thread %s is executing.\n", name);
    sleep(2);

    printf("Thread %s is ending.\n", name);
    return NULL;
}