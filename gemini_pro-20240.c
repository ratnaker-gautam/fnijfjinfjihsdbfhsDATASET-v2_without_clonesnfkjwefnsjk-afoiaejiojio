//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: Ken Thompson
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#ifdef _WIN32
#include <process.h>
#else
#include <unistd.h>
#include <pthread.h>
#endif

typedef struct {
    int id;
    int seconds;
} thread_arg_t;

void *thread_fnc(void *arg) {
    thread_arg_t *args = (thread_arg_t *)arg;
    int sleep_time = args->seconds;
    printf("Thread %d started, sleeping for %d seconds.\n", args->id, sleep_time);
    sleep(sleep_time);
    printf("Thread %d finished sleeping.\n", args->id);
    return NULL;
}

int main() {
    int num_threads = 10;
    thread_arg_t thread_args[num_threads];
    srand(time(NULL));

    for (int i = 0; i < num_threads; i++) {
        thread_args[i].id = i;
        thread_args[i].seconds = rand() % 10 + 1;
    }

#ifdef _WIN32
    HANDLE thread_handles[num_threads];
    for (int i = 0; i < num_threads; i++) {
        thread_handles[i] =
            (HANDLE)_beginthread(thread_fnc, 0, (void *)&thread_args[i]);
    }
    WaitForMultipleObjects(num_threads, thread_handles, TRUE, INFINITE);
#else
    pthread_t thread_handles[num_threads];
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&thread_handles[i], NULL, thread_fnc,
                       (void *)&thread_args[i]);
    }
    for (int i = 0; i < num_threads; i++) {
        pthread_join(thread_handles[i], NULL);
    }
#endif

    printf("Main thread finished waiting for all threads to complete.\n");
    return 0;
}