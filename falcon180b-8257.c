//Falcon-180B DATASET v1.0 Category: System event logger ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 50

typedef struct {
    time_t timestamp;
    char message[MAX_EVENT_LENGTH];
} Event;

void log_event(char* message) {
    Event event;
    time(&event.timestamp);
    strncpy(event.message, message, MAX_EVENT_LENGTH);
    event.message[MAX_EVENT_LENGTH - 1] = '\0';

    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: could not open event log file.\n");
        return;
    }

    fprintf(log_file, "%s\n", ctime(&event.timestamp));
    fprintf(log_file, "%s\n", event.message);

    fclose(log_file);
}

int main() {
    srand(time(NULL));

    Event events[MAX_EVENTS];
    int num_events = 0;

    while (1) {
        int event_type = rand() % 5;
        switch (event_type) {
            case 0:
                log_event("System started.");
                break;
            case 1:
                log_event("User logged in.");
                break;
            case 2:
                log_event("File created.");
                break;
            case 3:
                log_event("File deleted.");
                break;
            case 4:
                log_event("System shutdown.");
                break;
            default:
                printf("Error: invalid event type.\n");
        }

        if (num_events >= MAX_EVENTS) {
            break;
        }

        num_events++;
    }

    return 0;
}