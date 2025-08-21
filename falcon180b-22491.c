//Falcon-180B DATASET v1.0 Category: System event logger ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} event_t;

void log_event(char* event) {
    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    event_t event_data;
    strncpy(event_data.event, event, MAX_EVENT_LENGTH);
    event_data.timestamp = time(NULL);

    fwrite(&event_data, sizeof(event_t), 1, log_file);

    fclose(log_file);
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Example events
    char* events[] = {
        "Program started",
        "User logged in",
        "File saved",
        "Error occurred",
        "Connection lost"
    };

    int num_events = sizeof(events) / sizeof(events[0]);

    for (int i = 0; i < num_events; i++) {
        log_event(events[i]);
        printf("%s\n", events[i]);
    }

    return 0;
}