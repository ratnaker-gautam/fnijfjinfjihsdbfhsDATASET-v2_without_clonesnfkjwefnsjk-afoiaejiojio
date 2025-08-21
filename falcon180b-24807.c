//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define MAX_EVENT_NUM 100
#define MAX_EVENT_LEN 100

typedef struct {
    char event[MAX_EVENT_LEN];
    time_t timestamp;
} Event;

Event event_buffer[MAX_EVENT_NUM];
int event_index = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void log_event(const char* event_str) {
    pthread_mutex_lock(&mutex);
    strncpy(event_buffer[event_index].event, event_str, MAX_EVENT_LEN);
    event_buffer[event_index].timestamp = time(NULL);
    event_index = (event_index + 1) % MAX_EVENT_NUM;
    pthread_mutex_unlock(&mutex);
}

void print_event_log() {
    pthread_mutex_lock(&mutex);
    printf("Event log:\n");
    for (int i = 0; i < MAX_EVENT_NUM; i++) {
        if (event_buffer[i].event[0]!= '\0') {
            printf("%s: %s\n", ctime(&event_buffer[i].timestamp), event_buffer[i].event);
        }
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char event_str[MAX_EVENT_LEN];
        snprintf(event_str, MAX_EVENT_LEN, "Event %d: %d", i, rand() % 100);
        log_event(event_str);
        sleep(1);
    }

    print_event_log();

    return 0;
}