//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_BAGS 10
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int id;
} Baggage;

typedef struct {
    Baggage bags[MAX_BAGS];
    int count;
    pthread_mutex_t lock;
    pthread_cond_t cond_var;
} BaggageHandler;

BaggageHandler handler;

void* load_baggage(void* arg) {
    for (int i = 0; i < MAX_BAGS; i++) {
        pthread_mutex_lock(&handler.lock);
        while (handler.count >= MAX_BAGS) {
            pthread_cond_wait(&handler.cond_var, &handler.lock);
        }

        handler.bags[handler.count].id = i + 1;
        snprintf(handler.bags[handler.count].name, MAX_NAME_LENGTH, "Baggage_%d", i + 1);
        handler.count++;
        printf("Loaded: %s\n", handler.bags[handler.count - 1].name);

        pthread_cond_signal(&handler.cond_var);
        pthread_mutex_unlock(&handler.lock);
        sleep(1);
    }
    return NULL;
}

void* service_baggage(void* arg) {
    for (int i = 0; i < MAX_BAGS; i++) {
        pthread_mutex_lock(&handler.lock);
        while (handler.count <= 0) {
            pthread_cond_wait(&handler.cond_var, &handler.lock);
        }

        printf("Serviced: %s\n", handler.bags[handler.count - 1].name);
        handler.count--;

        pthread_cond_signal(&handler.cond_var);
        pthread_mutex_unlock(&handler.lock);
        sleep(2);
    }
    return NULL;
}

int main() {
    pthread_t loader_thread, server_thread;

    handler.count = 0;
    pthread_mutex_init(&handler.lock, NULL);
    pthread_cond_init(&handler.cond_var, NULL);

    pthread_create(&loader_thread, NULL, load_baggage, NULL);
    pthread_create(&server_thread, NULL, service_baggage, NULL);

    pthread_join(loader_thread, NULL);
    pthread_join(server_thread, NULL);

    pthread_mutex_destroy(&handler.lock);
    pthread_cond_destroy(&handler.cond_var);

    return 0;
}