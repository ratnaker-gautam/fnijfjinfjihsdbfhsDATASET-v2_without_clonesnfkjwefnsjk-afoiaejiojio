//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define MAX_THREADS 10

typedef struct {
    char message[100];
    time_t timestamp;
} Event;

typedef struct {
    int id;
    char name[20];
} Player;

Event events[MAX_EVENTS];
int event_count = 0;
int event_read = 0;
int event_write = 0;

pthread_mutex_t event_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t event_cond = PTHREAD_COND_INITIALIZER;

void log_event(char *message) {
    pthread_mutex_lock(&event_mutex);
    while (event_count >= MAX_EVENTS) {
        pthread_cond_wait(&event_cond, &event_mutex);
    }
    strcpy(events[event_count].message, message);
    events[event_count].timestamp = time(NULL);
    event_count++;
    pthread_mutex_unlock(&event_mutex);
    pthread_cond_signal(&event_cond);
}

void *event_logger(void *arg) {
    Player *player = (Player *) arg;
    char message[100];

    sprintf(message, "Player %d joined the game at %s", player->id, ctime(&player->id));
    log_event(message);

    for (int i = 0; i < MAX_EVENTS; i++) {
        if (events[i].timestamp!= 0) {
            printf("%s - %s\n", ctime(&events[i].timestamp), events[i].message);
        }
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_THREADS];
    Player players[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        sprintf(players[i].name, "Player %d", i + 1);
        pthread_create(&threads[i], NULL, event_logger, &players[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}