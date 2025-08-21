//Falcon-180B DATASET v1.0 Category: System event logger ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_LENGTH 64

typedef struct {
    char message[EVENT_LENGTH];
    time_t timestamp;
} Event;

int main() {
    Event events[MAX_EVENTS];
    int event_count = 0;
    FILE* log_file = NULL;

    if ((log_file = fopen("event_log.txt", "a")) == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }

    while (1) {
        printf("Enter an event (or type 'quit' to exit):\n");
        fflush(stdout);
        fgets(events[event_count].message, EVENT_LENGTH, stdin);

        if (strcmp(events[event_count].message, "quit") == 0) {
            break;
        }

        time(&events[event_count].timestamp);
        event_count++;

        if (event_count == MAX_EVENTS) {
            printf("Error: Event log is full. Please exit and review the log.\n");
            exit(1);
        }
    }

    fprintf(log_file, "---------------------------------\n");
    fprintf(log_file, "Event Log - %s\n", ctime(&events[0].timestamp));
    fprintf(log_file, "---------------------------------\n");

    for (int i = 0; i < event_count; i++) {
        fprintf(log_file, "[%s] %s\n", ctime(&events[i].timestamp), events[i].message);
    }

    fprintf(log_file, "---------------------------------\n");
    fclose(log_file);

    printf("Event log saved to event_log.txt\n");

    return 0;
}