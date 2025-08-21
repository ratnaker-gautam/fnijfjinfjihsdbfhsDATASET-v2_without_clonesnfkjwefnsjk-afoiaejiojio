//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: minimalist
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// Defines the type and signature of the thread function
typedef void* (*thread_func_t)(void*);

// Structure to hold thread attributes, such as the starting function and arguments
typedef struct thread_attr_t {
    thread_func_t func;
    void* arg;
} thread_attr_t;

// Initializes a thread attribute structure
void thread_attr_init(thread_attr_t* attr, thread_func_t func, void* arg) {
    attr->func = func;
    attr->arg = arg;
}

// Creates a new thread with the given attributes
int thread_create(pthread_t* thread, const thread_attr_t* attr) {
    return pthread_create(thread, NULL, attr->func, attr->arg);
}

// Waits for the specified thread to terminate
int thread_join(pthread_t thread) {
    return pthread_join(thread, NULL);
}

// Thread function to print a message
void* thread_func(void* arg) {
    printf("Hello from thread %d\n", (int) arg);
    return NULL;
}

int main() {
    // Create a thread attribute structure
    thread_attr_t attr;
    thread_attr_init(&attr, thread_func, (void*) 0);

    // Create a new thread
    pthread_t thread;
    thread_create(&thread, &attr);

    // Wait for the thread to terminate
    thread_join(thread);

    return 0;
}