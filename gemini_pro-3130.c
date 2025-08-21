//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    pthread_t thread;
    void *(*start_routine)(void *);
    void *arg;
} cyberpunk_thread_t;

cyberpunk_thread_t* cyberpunk_create_thread(void *(*start_routine)(void *), void *arg) {
    cyberpunk_thread_t *thread = malloc(sizeof(cyberpunk_thread_t));
    if (thread == NULL) {
        return NULL;
    }
    int err = pthread_create(&thread->thread, NULL, start_routine, arg);
    if (err != 0) {
        free(thread);
        return NULL;
    }
    return thread;
}

void cyberpunk_join_thread(cyberpunk_thread_t *thread) {
    pthread_join(thread->thread, NULL);
    free(thread);
}

int main() {
    void *thread_function(void *arg) {
        printf("Thread %d: Hello, Night City!\n", (int)arg);
        return NULL;
    }

    int num_threads = 5;
    cyberpunk_thread_t *threads[num_threads];

    // Create the threads.
    for (int i = 0; i < num_threads; i++) {
        threads[i] = cyberpunk_create_thread(thread_function, (void *)i);
        if (threads[i] == NULL) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    // Join the threads.
    for (int i = 0; i < num_threads; i++) {
        cyberpunk_join_thread(threads[i]);
    }

    return 0;
}