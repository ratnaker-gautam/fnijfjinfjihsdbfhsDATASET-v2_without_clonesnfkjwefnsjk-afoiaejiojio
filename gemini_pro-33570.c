//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: active
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Active object implementation
typedef struct {
    pthread_t tid;
    pthread_mutex_t lock;
    pthread_cond_t cond;
    int value;
} active_object;

// Initialize an active object
void active_object_init(active_object *ao) {
    pthread_mutex_init(&ao->lock, NULL);
    pthread_cond_init(&ao->cond, NULL);
    ao->value = 0;
}

// Destroy an active object
void active_object_destroy(active_object *ao) {
    pthread_mutex_destroy(&ao->lock);
    pthread_cond_destroy(&ao->cond);
}

// Increment the value of the active object
void active_object_inc(active_object *ao) {
    pthread_mutex_lock(&ao->lock);
    ao->value++;
    pthread_cond_signal(&ao->cond);
    pthread_mutex_unlock(&ao->lock);
}

// Decrement the value of the active object
void active_object_dec(active_object *ao) {
    pthread_mutex_lock(&ao->lock);
    ao->value--;
    pthread_cond_signal(&ao->cond);
    pthread_mutex_unlock(&ao->lock);
}

// Wait for the value of the active object to reach a certain value
void active_object_wait(active_object *ao, int value) {
    pthread_mutex_lock(&ao->lock);
    while (ao->value != value) {
        pthread_cond_wait(&ao->cond, &ao->lock);
    }
    pthread_mutex_unlock(&ao->lock);
}

// Thread function
void *thread_func(void *arg) {
    active_object *ao = (active_object *)arg;

    // Increment the value of the active object
    active_object_inc(ao);

    // Wait for the value of the active object to reach 10
    active_object_wait(ao, 10);

    // Decrement the value of the active object
    active_object_dec(ao);

    return NULL;
}

int main() {
    // Create an active object
    active_object ao;
    active_object_init(&ao);

    // Create a thread
    pthread_t tid;
    pthread_create(&tid, NULL, thread_func, &ao);

    // Join the thread
    pthread_join(tid, NULL);

    // Destroy the active object
    active_object_destroy(&ao);

    return 0;
}