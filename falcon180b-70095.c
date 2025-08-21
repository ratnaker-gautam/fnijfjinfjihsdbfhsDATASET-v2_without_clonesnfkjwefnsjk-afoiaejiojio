//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 10
#define MAX_RESOURCES 5

int g_thread_count = 0;
int g_resource_count = 0;

sem_t g_semaphore;
int g_resources[MAX_RESOURCES];

void init_semaphore() {
    sem_init(&g_semaphore, 0, MAX_RESOURCES);
}

void acquire_resource(int resource_id) {
    sem_wait(&g_semaphore);
    g_resources[resource_id] = 1;
}

void release_resource(int resource_id) {
    g_resources[resource_id] = 0;
    sem_post(&g_semaphore);
}

void* thread_function(void* arg) {
    int thread_id = *(int*)arg;
    int resource_id;

    printf("Thread %d started\n", thread_id);

    for (int i = 0; i < 10; i++) {
        resource_id = rand() % MAX_RESOURCES;
        acquire_resource(resource_id);
        printf("Thread %d acquired resource %d\n", thread_id, resource_id);
        sleep(1);
        release_resource(resource_id);
        printf("Thread %d released resource %d\n", thread_id, resource_id);
        sleep(1);
    }

    printf("Thread %d finished\n", thread_id);
    return NULL;
}

int main() {
    init_semaphore();

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread_function, (void*)&i);
        printf("Thread %d created\n", i);
        sleep(1);
    }

    return 0;
}