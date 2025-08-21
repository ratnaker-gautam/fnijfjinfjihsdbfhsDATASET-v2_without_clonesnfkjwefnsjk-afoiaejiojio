//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 256

typedef struct {
    char timestamp[32];
    char event[EVENT_SIZE];
} Event;

Event events[MAX_EVENTS];
int head = 0, tail = 0;

void log_event(char *event_desc) {
    time_t now;
    struct tm *local;

    if ((head + 1) % MAX_EVENTS == tail) {
        printf("Error: Event log is full.\n");
        return;
    }

    time(&now);
    local = localtime(&now);

    strftime(events[head].timestamp, sizeof(events[head].timestamp), "%Y-%m-%d %H:%M:%S", local);

    strncpy(events[head].event, event_desc, sizeof(events[head].event) - 1);
    events[head].event[sizeof(events[head].event) - 1] = '\0';

    head++;
}

void print_event_log() {
    int i;

    if (head == tail) {
        printf("Event log is empty.\n");
        return;
    }

    printf("\nEvent Log:\n");
    printf("-------------------------------------------------------------\n");

    for (i = tail; i < head; i++) {
        printf("%s: %s\n", events[i].timestamp, events[i].event);
    }

    printf("-------------------------------------------------------------\n");
}

int main() {
    char event_desc[EVENT_SIZE];
    int i;

    while (1) {
        printf("Enter event description (type 'exit' to quit): ");
        fgets(event_desc, sizeof(event_desc), stdin);

        if (strstr(event_desc, "exit") != NULL) {
            break;
        }

        log_event(event_desc);
    }

    print_event_log();

    return 0;
}