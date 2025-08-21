//Falcon-180B DATASET v1.0 Category: System event logger ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define LOG_FILE "event_log.txt"
#define BUFFER_SIZE 1024
#define MAX_EVENTS 1000

typedef struct {
    char message[BUFFER_SIZE];
    time_t timestamp;
} Event;

Event event_buffer[MAX_EVENTS];
int event_count = 0;

void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer is full!\n");
        return;
    }

    strncpy(event_buffer[event_count].message, message, BUFFER_SIZE);
    event_buffer[event_count].timestamp = time(NULL);
    event_count++;
}

void write_log_to_file() {
    FILE* log_file = fopen(LOG_FILE, "w");

    if (log_file == NULL) {
        fprintf(stderr, "Could not open log file for writing!\n");
        return;
    }

    for (int i = 0; i < event_count; i++) {
        fprintf(log_file, "%s - %ld\n", event_buffer[i].message, event_buffer[i].timestamp);
    }

    fclose(log_file);
}

void* log_thread(void* arg) {
    sleep(10);
    write_log_to_file();
    return NULL;
}

int main() {
    srand(time(NULL));

    log_event("Program started.");

    pthread_t log_thread_id;
    pthread_create(&log_thread_id, NULL, log_thread, NULL);

    // Simulate some events
    for (int i = 0; i < 10; i++) {
        char message[BUFFER_SIZE];
        sprintf(message, "Event %d occurred at time %ld.", i + 1, time(NULL));
        log_event(message);
    }

    // Wait for the log thread to finish
    pthread_join(log_thread_id, NULL);

    return 0;
}