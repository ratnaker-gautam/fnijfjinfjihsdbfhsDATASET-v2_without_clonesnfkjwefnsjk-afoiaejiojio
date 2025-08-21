//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_EVENTS 100

struct event {
    int id;
    time_t timestamp;
    char *description;
};

struct time_machine {
    sem_t mutex;
    struct event events[MAX_EVENTS];
    int num_events;
};

struct time_traveler {
    struct time_machine *tm;
    int id;
    pthread_t thread;
};

void *time_traveler_thread(void *arg) {
    struct time_traveler *tt = (struct time_traveler *)arg;

    while (true) {
        sem_wait(&tt->tm->mutex);

        if (tt->tm->num_events == 0) {
            sem_post(&tt->tm->mutex);
            continue;
        }

        struct event *e = &tt->tm->events[tt->tm->num_events - 1];
        printf("Time traveler %d: %s (%ld)\n", tt->id, e->description, e->timestamp);
        tt->tm->num_events--;

        sem_post(&tt->tm->mutex);

        sleep(rand() % 5);
    }

    return NULL;
}

int main() {
    struct time_machine tm;
    sem_init(&tm.mutex, 0, 1);
    tm.num_events = 0;

    struct time_traveler tts[4];
    for (int i = 0; i < 4; i++) {
        tts[i].tm = &tm;
        tts[i].id = i + 1;
        pthread_create(&tts[i].thread, NULL, time_traveler_thread, &tts[i]);
    }

    srand(time(NULL));

    while (true) {
        sem_wait(&tm.mutex);

        if (tm.num_events == MAX_EVENTS) {
            sem_post(&tm.mutex);
            continue;
        }

        struct event *e = &tm.events[tm.num_events];
        e->id = rand() % 100;
        e->timestamp = time(NULL);
        e->description = (char *)malloc(100);
        sprintf(e->description, "Event %d occurred at %ld", e->id, e->timestamp);
        tm.num_events++;

        sem_post(&tm.mutex);

        sleep(rand() % 5);
    }

    return 0;
}