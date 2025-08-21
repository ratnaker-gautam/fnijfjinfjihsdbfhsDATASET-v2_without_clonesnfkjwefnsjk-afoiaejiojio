//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_THREADS 10

typedef struct {
    char *name;
    int id;
} thread_t;

void *thread_func(void *param) {
    thread_t *thread = (thread_t *)param;
    printf("Thread %d started: %s\n", thread->id, thread->name);
    sleep(1);
    printf("Thread %d finished: %s\n", thread->id, thread->name);
    return NULL;
}

int main() {
    thread_t threads[MAX_THREADS];
    int num_threads = 0;

    while (num_threads < MAX_THREADS) {
        char name[MAX_SIZE];
        printf("Enter thread name: ");
        scanf("%s", name);

        if (strlen(name) == 0) {
            printf("Invalid thread name.\n");
            continue;
        }

        int id = rand() % MAX_THREADS;
        while (id == 0 || threads[id].name!= NULL) {
            id = rand() % MAX_THREADS;
        }

        threads[id].name = strdup(name);
        threads[id].id = id;
        num_threads++;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_t thread_id;
        int ret = pthread_create(&thread_id, NULL, thread_func, &threads[i]);

        if (ret!= 0) {
            printf("Error creating thread %d: %s\n", i, strerror(ret));
            exit(1);
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_t thread_id = threads[i].id;
        int ret = pthread_join(thread_id, NULL);

        if (ret!= 0) {
            printf("Error joining thread %d: %s\n", i, strerror(ret));
            exit(1);
        }
    }

    return 0;
}