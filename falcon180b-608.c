//Falcon-180B DATASET v1.0 Category: System event logger ; Style: statistical
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<pthread.h>
#include<semaphore.h>

#define MAX_EVENTS 10
#define EVENT_SIZE 50

typedef struct {
    char event_type[EVENT_SIZE];
    char event_desc[EVENT_SIZE];
    time_t event_time;
} event_t;

event_t event_log[MAX_EVENTS];
int event_count = 0;

sem_t mutex;
sem_t full;
sem_t empty;

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, MAX_EVENTS);
}

void log_event(char* event_type, char* event_desc) {
    struct tm* current_time;
    time_t now;

    time(&now);
    current_time = localtime(&now);

    strftime(event_log[event_count].event_time, EVENT_SIZE, "%Y-%m-%d %H:%M:%S", current_time);
    strncpy(event_log[event_count].event_type, event_type, EVENT_SIZE - 1);
    strncpy(event_log[event_count].event_desc, event_desc, EVENT_SIZE - 1);

    event_count++;

    if(event_count == MAX_EVENTS)
        event_count = 0;
}

void* producer_thread(void* arg) {
    int i;

    for(i = 0; i < 10; i++) {
        sem_wait(&empty);
        sem_wait(&mutex);

        log_event("Producer", "Produced event");

        sem_post(&mutex);
        sem_post(&full);

        sleep(1);
    }

    return NULL;
}

void* consumer_thread(void* arg) {
    int i;

    for(i = 0; i < 20; i++) {
        sem_wait(&full);
        sem_wait(&mutex);

        printf("%s - %s\n", event_log[event_count % MAX_EVENTS].event_time, event_log[event_count % MAX_EVENTS].event_desc);

        event_count++;

        sem_post(&mutex);
        sem_post(&empty);

        sleep(2);
    }

    return NULL;
}

int main() {
    pthread_t producer, consumer;

    init_semaphores();

    pthread_create(&producer, NULL, producer_thread, NULL);
    pthread_create(&consumer, NULL, consumer_thread, NULL);

    pthread_join(producer, NULL);
    pthread_join(consumer, NULL);

    return 0;
}