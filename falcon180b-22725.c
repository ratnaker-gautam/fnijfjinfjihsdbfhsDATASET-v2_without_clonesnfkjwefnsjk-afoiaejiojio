//Falcon-180B DATASET v1.0 Category: System event logger ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 100
#define MAX_EVENTS 1000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* event) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

    Event* new_event = (Event*) malloc(sizeof(Event));
    if (new_event == NULL) {
        printf("Out of memory\n");
        return;
    }

    strncpy(new_event->event, event, MAX_EVENT_SIZE);
    new_event->timestamp = now;

    FILE* file = fopen("event_log.txt", "a");
    if (file == NULL) {
        printf("Error opening file\n");
        free(new_event);
        return;
    }

    fprintf(file, "%s - %s\n", timestamp, new_event->event);
    fclose(file);
}

void print_events() {
    FILE* file = fopen("event_log.txt", "r");
    if (file == NULL) {
        printf("No events\n");
        return;
    }

    Event events[MAX_EVENTS];
    int num_events = 0;

    while (fscanf(file, "%s - %s\n", events[num_events].event, events[num_events].timestamp)!= EOF) {
        num_events++;
    }

    fclose(file);

    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

int main() {
    log_event("Program started");

    printf("Press any key to exit...\n");
    getchar();

    log_event("Program exited");

    return 0;
}