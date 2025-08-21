//Falcon-180B DATASET v1.0 Category: System event logger ; Style: realistic
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    char *event_type;
    char *event_message;
    time_t event_timestamp;
} Event;

pthread_mutex_t event_log_mutex = PTHREAD_MUTEX_INITIALIZER;
FILE *event_log_file = NULL;

void init_event_logging() {
    event_log_file = fopen(EVENT_LOG_FILE, "a");
    if (event_log_file == NULL) {
        printf("Failed to open event log file.\n");
        exit(1);
    }
}

void write_event_to_log(Event *event) {
    pthread_mutex_lock(&event_log_mutex);
    fprintf(event_log_file, "Event Type: %s\nEvent Message: %s\nEvent Timestamp: %s\n\n", event->event_type, event->event_message, ctime(&event->event_timestamp));
    pthread_mutex_unlock(&event_log_mutex);
    fflush(event_log_file);
}

void log_event(char *event_type, char *event_message) {
    Event event;
    event.event_type = strdup(event_type);
    event.event_message = strdup(event_message);
    event.event_timestamp = time(NULL);

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, (void *)write_event_to_log, (void *)&event);
}

int main() {
    init_event_logging();

    for (int i = 0; i < MAX_EVENTS; i++) {
        log_event("Example Event", "This is an example event.");
    }

    fclose(event_log_file);
    return 0;
}