//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 10
#define PATTERN_LENGTH 50

char pattern[PATTERN_LENGTH];
int thread_id;

void *print_pattern(void *arg) {
    int i, j;

    thread_id = *(int *) arg;
    for (i = 0; i < PATTERN_LENGTH; i++) {
        for (j = 0; j < i; j++) {
            printf(" ");
        }
        printf("%d ", thread_id);
    }
    printf("\n");
    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, rc;
    void *status;

    srand(time(NULL));
    for (i = 0; i < PATTERN_LENGTH; i++) {
        pattern[i] = '0' + rand() % 10;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, print_pattern, (void *) &i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], &status);
        if (rc) {
            printf("Error: unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}