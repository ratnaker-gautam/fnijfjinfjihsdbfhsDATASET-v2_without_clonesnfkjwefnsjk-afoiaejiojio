//Falcon-180B DATASET v1.0 Category: System event logger ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_LENGTH 100
#define MAX_EVENTS 1000

struct event {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
};

FILE *log_file;
int num_events = 0;

void log_event(const char *message) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    struct event new_event;
    strncpy(new_event.message, message, MAX_EVENT_LENGTH);
    new_event.timestamp = time(NULL);

    if (log_file == NULL) {
        log_file = fopen("event_log.txt", "w");
        if (log_file == NULL) {
            printf("Error: Unable to open log file.\n");
            return;
        }
    }

    fprintf(log_file, "%s - %ld\n", new_event.message, new_event.timestamp);
    fflush(log_file);

    num_events++;
}

void print_log() {
    if (log_file == NULL || num_events == 0) {
        printf("No events to display.\n");
        return;
    }

    rewind(log_file);
    printf("Event log:\n");

    char line[MAX_EVENT_LENGTH + 20]; // +20 for timestamp and newline
    while (fgets(line, sizeof(line), log_file)!= NULL) {
        printf("%s", line);
    }
}

int main() {
    log_file = fopen("event_log.txt", "r");
    if (log_file!= NULL) {
        fclose(log_file);
        log_file = NULL;
    }

    printf("Welcome to the Event Logger!\n");
    while (1) {
        char input[MAX_EVENT_LENGTH];
        printf("Enter an event to log (up to %d characters): ", MAX_EVENT_LENGTH - 1);
        fgets(input, sizeof(input), stdin);

        if (strlen(input) > 0 && input[strlen(input) - 1] == '\n') {
            input[strlen(input) - 1] = '\0';
        }

        log_event(input);
    }

    return 0;
}