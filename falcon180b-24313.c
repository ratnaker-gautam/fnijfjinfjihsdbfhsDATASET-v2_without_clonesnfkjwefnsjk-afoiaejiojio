//Falcon-180B DATASET v1.0 Category: System event logger ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LEN 256
#define EVENT_FILE "events.log"

typedef struct {
    char message[MAX_EVENT_LEN];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char* message) {
    time_t now = time(NULL);
    strncpy(events[event_count].message, message, MAX_EVENT_LEN-1);
    events[event_count].timestamp = now;
    event_count++;
    if (event_count >= MAX_EVENTS) {
        event_count = 0;
    }
}

void* event_logger(void* arg) {
    while (1) {
        sleep(5);
        FILE* fp = fopen(EVENT_FILE, "a");
        if (fp == NULL) {
            printf("Error opening event file\n");
            continue;
        }
        for (int i = 0; i < event_count; i++) {
            fprintf(fp, "%s (%ld)\n", events[i].message, events[i].timestamp);
        }
        fclose(fp);
    }
    return NULL;
}

int main() {
    pthread_t thread;
    pthread_create(&thread, NULL, event_logger, NULL);

    log_event("Program started");
    log_event("Some event occurred");

    pthread_join(thread, NULL);
    return 0;
}