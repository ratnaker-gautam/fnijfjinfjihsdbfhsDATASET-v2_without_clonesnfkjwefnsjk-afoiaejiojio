//Falcon-180B DATASET v1.0 Category: System event logger ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "event_log.txt"

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* event) {
    FILE* file = fopen(EVENT_FILE, "a");
    if(file == NULL) {
        printf("Error: Could not open event log file.\n");
        return;
    }

    Event event_data;
    strncpy(event_data.event, event, MAX_EVENT_SIZE);
    event_data.timestamp = time(NULL);

    fwrite(&event_data, sizeof(event_data), 1, file);
    fclose(file);

    printf("Logged event: %s\n", event);
}

int main() {
    setbuf(stdout, NULL);

    int num_events = 0;
    Event events[MAX_EVENTS];

    while(1) {
        printf("Enter an event to log (or type 'exit' to quit):\n");
        fflush(stdout);

        char event[MAX_EVENT_SIZE];
        fgets(event, MAX_EVENT_SIZE, stdin);

        if(strcmp(event, "exit") == 0) {
            break;
        }

        log_event(event);
        num_events++;

        if(num_events >= MAX_EVENTS) {
            printf("Event log is full. Exiting...\n");
            break;
        }
    }

    return 0;
}