//Falcon-180B DATASET v1.0 Category: System event logger ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 64

typedef struct event_t {
    char type[EVENT_SIZE];
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(Event* event) {
    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    fprintf(log_file, "%s - %s (%ld)\n", event->type, event->message, event->timestamp);
    fclose(log_file);
}

int main() {
    srand(time(NULL));

    Event events[MAX_EVENTS];
    int num_events = 0;

    while (num_events < MAX_EVENTS) {
        int event_type = rand() % 5;
        switch (event_type) {
            case 0:
                strcpy(events[num_events].type, "INFO");
                strcpy(events[num_events].message, "Program started.");
                break;
            case 1:
                strcpy(events[num_events].type, "WARNING");
                strcpy(events[num_events].message, "Memory usage exceeds 50%.");
                break;
            case 2:
                strcpy(events[num_events].type, "ERROR");
                strcpy(events[num_events].message, "File not found.");
                break;
            case 3:
                strcpy(events[num_events].type, "DEBUG");
                strcpy(events[num_events].message, "Variable xyz assigned value 42.");
                break;
            case 4:
                strcpy(events[num_events].type, "CRITICAL");
                strcpy(events[num_events].message, "Database connection failed.");
                break;
        }

        time_t now = time(NULL);
        events[num_events].timestamp = now;

        log_event(&events[num_events]);
        num_events++;
    }

    return 0;
}