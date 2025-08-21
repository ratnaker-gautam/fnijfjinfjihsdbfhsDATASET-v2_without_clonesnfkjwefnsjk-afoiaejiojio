//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_THREADS 100
#define MAX_THREAD_STACK_SIZE 1024 * 1024 // 1 MB

typedef struct {
    void *stack;
    size_t stack_size;
    char name[16];
} thread_t;

void *monitor_thread(void *arg) {
    thread_t *thread = (thread_t *) arg;
    char *stack_top = (char *) thread->stack + thread->stack_size;

    while (1) {
        size_t used_bytes = stack_top - (char *) thread->stack;
        printf("Thread %s is using %zu bytes of RAM.\n", thread->name, used_bytes);
        sleep(1);
    }

    return NULL;
}

int main() {
    thread_t threads[MAX_THREADS];
    size_t num_threads = 0;

    while (num_threads < MAX_THREADS) {
        printf("Enter name of thread (or 'q' to quit): ");
        scanf("%15s", threads[num_threads].name);

        if (strcmp(threads[num_threads].name, "q") == 0) {
            break;
        }

        threads[num_threads].stack_size = MAX_THREAD_STACK_SIZE;
        threads[num_threads].stack = malloc(threads[num_threads].stack_size);
        if (threads[num_threads].stack == NULL) {
            printf("Error: Failed to allocate memory for thread stack.\n");
            exit(1);
        }

        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, monitor_thread, &threads[num_threads])!= 0) {
            printf("Error: Failed to create thread.\n");
            exit(1);
        }

        num_threads++;
    }

    while (1) {
        sleep(1);
    }

    return 0;
}