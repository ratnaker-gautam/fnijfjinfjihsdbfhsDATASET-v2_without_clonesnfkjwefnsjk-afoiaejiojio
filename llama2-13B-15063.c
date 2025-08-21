//LLAMA2-13B DATASET v1.0 Category: Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 5
#define MAX_STRING_LENGTH 1024

typedef struct {
    char *str;
    int len;
} string_t;

void *thread_func(void *arg) {
    string_t *str = arg;
    int i;

    for (i = 0; i < 10; i++) {
        printf("Thread %p: %s\n", pthread_self(), str->str);
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    string_t strings[MAX_THREADS];
    sem_t sem;

    sem_init(&sem, 0, MAX_THREADS);

    for (int i = 0; i < MAX_THREADS; i++) {
        strings[i].str = malloc(MAX_STRING_LENGTH);
        strings[i].len = rand() % MAX_STRING_LENGTH;
        snprintf(strings[i].str, MAX_STRING_LENGTH, "Thread %d: %s", i, strings[i].str);

        pthread_create(&threads[i], NULL, thread_func, (void *)&strings[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sem_destroy(&sem);

    return 0;
}