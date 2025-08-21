//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Error codes
enum {
    ERR_NONE = 0,
    ERR_THREAD_CREATE,
    ERR_THREAD_JOIN,
    ERR_THREAD_DETACH,
    ERR_MUTEX_INIT,
    ERR_MUTEX_DESTROY,
    ERR_MUTEX_LOCK,
    ERR_MUTEX_UNLOCK,
    ERR_COND_INIT,
    ERR_COND_DESTROY,
    ERR_COND_SIGNAL,
    ERR_COND_WAIT,
    ERR_COND_BROADCAST
};

// Error handling function
void error_handler(int err_code) {
    switch (err_code) {
        case ERR_NONE:
            break;
        case ERR_THREAD_CREATE:
            perror("pthread_create");
            break;
        case ERR_THREAD_JOIN:
            perror("pthread_join");
            break;
        case ERR_THREAD_DETACH:
            perror("pthread_detach");
            break;
        case ERR_MUTEX_INIT:
            perror("pthread_mutex_init");
            break;
        case ERR_MUTEX_DESTROY:
            perror("pthread_mutex_destroy");
            break;
        case ERR_MUTEX_LOCK:
            perror("pthread_mutex_lock");
            break;
        case ERR_MUTEX_UNLOCK:
            perror("pthread_mutex_unlock");
            break;
        case ERR_COND_INIT:
            perror("pthread_cond_init");
            break;
        case ERR_COND_DESTROY:
            perror("pthread_cond_destroy");
            break;
        case ERR_COND_SIGNAL:
            perror("pthread_cond_signal");
            break;
        case ERR_COND_WAIT:
            perror("pthread_cond_wait");
            break;
        case ERR_COND_BROADCAST:
            perror("pthread_cond_broadcast");
            break;
        default:
            fprintf(stderr, "Unknown error code: %d\n", err_code);
    }
    exit(1);
}

// Thread function
void *thread_function(void *arg) {
    int *err_code = (int *)arg;
    int ret;

    // Create a mutex
    pthread_mutex_t mutex;
    ret = pthread_mutex_init(&mutex, NULL);
    if (ret != 0) {
        *err_code = ERR_MUTEX_INIT;
        return NULL;
    }

    // Lock the mutex
    ret = pthread_mutex_lock(&mutex);
    if (ret != 0) {
        *err_code = ERR_MUTEX_LOCK;
        return NULL;
    }

    // Wait on the condition variable
    pthread_cond_t cond;
    ret = pthread_cond_init(&cond, NULL);
    if (ret != 0) {
        *err_code = ERR_COND_INIT;
        return NULL;
    }

    ret = pthread_cond_wait(&cond, &mutex);
    if (ret != 0) {
        *err_code = ERR_COND_WAIT;
        return NULL;
    }

    // Unlock the mutex
    ret = pthread_mutex_unlock(&mutex);
    if (ret != 0) {
        *err_code = ERR_MUTEX_UNLOCK;
        return NULL;
    }

    // Destroy the condition variable
    ret = pthread_cond_destroy(&cond);
    if (ret != 0) {
        *err_code = ERR_COND_DESTROY;
        return NULL;
    }

    // Destroy the mutex
    ret = pthread_mutex_destroy(&mutex);
    if (ret != 0) {
        *err_code = ERR_MUTEX_DESTROY;
        return NULL;
    }

    return NULL;
}

int main() {
    int err_code = ERR_NONE;
    pthread_t thread;

    // Create a thread
    int ret = pthread_create(&thread, NULL, thread_function, &err_code);
    if (ret != 0) {
        error_handler(ERR_THREAD_CREATE);
    }

    // Wait for the thread to finish
    ret = pthread_join(thread, NULL);
    if (ret != 0) {
        error_handler(ERR_THREAD_JOIN);
    }

    // Detach the thread
    ret = pthread_detach(thread);
    if (ret != 0) {
        error_handler(ERR_THREAD_DETACH);
    }

    if (err_code != ERR_NONE) {
        error_handler(err_code);
    }

    return 0;
}