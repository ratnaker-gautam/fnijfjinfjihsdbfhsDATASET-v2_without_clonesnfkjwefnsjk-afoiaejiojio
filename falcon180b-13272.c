//Falcon-180B DATASET v1.0 Category: System event logger ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_EVENTS 100
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    char type[50];
    char description[200];
    time_t timestamp;
} Event;

FILE *event_log_file;
pthread_mutex_t event_log_mutex = PTHREAD_MUTEX_INITIALIZER;

void log_event(Event event) {
    pthread_mutex_lock(&event_log_mutex);
    fprintf(event_log_file, "Timestamp: %s\nType: %s\nDescription: %s\n", ctime(&event.timestamp), event.type, event.description);
    fflush(event_log_file);
    pthread_mutex_unlock(&event_log_mutex);
}

void *event_logger(void *args) {
    char buffer[512];
    while (fgets(buffer, sizeof(buffer), stdin)!= NULL) {
        Event event;
        sscanf(buffer, "%s %s %s", event.type, event.description, NULL);
        event.timestamp = time(NULL);
        log_event(event);
    }
    return NULL;
}

int main() {
    event_log_file = fopen(EVENT_LOG_FILE, "w");
    if (event_log_file == NULL) {
        printf("Error opening event log file.\n");
        return 1;
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, event_logger, NULL);

    while (1) {
        sleep(1);
    }

    return 0;
}