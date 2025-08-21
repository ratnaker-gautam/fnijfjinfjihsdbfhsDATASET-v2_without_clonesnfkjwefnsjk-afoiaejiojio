//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SIZE 100
#define MAX_STR_LEN 50
#define MAX_NUM_THREADS 10
#define MAX_NUM_LOOPS 1000000

typedef struct {
    int id;
    char name[MAX_STR_LEN];
} thread_t;

void *runner(void *arg) {
    thread_t *t = arg;
    int i;
    for (i = 0; i < MAX_NUM_LOOPS; i++) {
        printf("Thread %d is running...\n", t->id);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int num_threads = rand() % MAX_NUM_THREADS + 1;
    thread_t threads[MAX_NUM_THREADS];
    int i;
    for (i = 0; i < num_threads; i++) {
        threads[i].id = i + 1;
        strcpy(threads[i].name, "Thread ");
        int len = strlen(threads[i].name);
        threads[i].name[len] = (char) ('0' + i);
        threads[i].name[len + 1] = '\0';
    }
    pthread_t thread_ids[MAX_NUM_THREADS];
    int rc;
    for (i = 0; i < num_threads; i++) {
        rc = pthread_create(&thread_ids[i], NULL, runner, &threads[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }
    for (i = 0; i < num_threads; i++) {
        pthread_join(thread_ids[i], NULL);
    }
    return 0;
}