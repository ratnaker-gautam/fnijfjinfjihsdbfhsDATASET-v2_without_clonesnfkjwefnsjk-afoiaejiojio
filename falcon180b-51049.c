//Falcon-180B DATASET v1.0 Category: System event logger ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 512

struct event_t {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
};

void log_event(char *message) {
    struct event_t event;
    strncpy(event.message, message, MAX_EVENT_LENGTH);
    event.timestamp = time(NULL);

    FILE *file = fopen("event_log.txt", "a");
    if (file == NULL) {
        printf("Error: Could not open event log file.\n");
        exit(1);
    }

    fprintf(file, "%s - %ld\n", event.message, event.timestamp);
    fclose(file);
}

void *event_logger(void *arg) {
    while (1) {
        sleep(5);
        log_event("System is running.");
    }
    return NULL;
}

int main() {
    pthread_t thread_id;

    pthread_create(&thread_id, NULL, event_logger, NULL);

    while (1) {
        char input[MAX_EVENT_LENGTH];
        printf("Enter an event to log: ");
        fgets(input, MAX_EVENT_LENGTH, stdin);
        log_event(input);
    }

    return 0;
}