//Falcon-180B DATASET v1.0 Category: System event logger ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_LENGTH 100
#define MAX_LOG_SIZE 1000

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_LOG_SIZE];
    int current_index;
} EventLog;

void init_event_log(EventLog *log) {
    log->current_index = 0;
}

void add_event(EventLog *log, const char *event_str) {
    Event new_event;
    strncpy(new_event.event, event_str, MAX_EVENT_LENGTH);
    new_event.timestamp = time(NULL);
    if (log->current_index >= MAX_LOG_SIZE) {
        printf("Event log is full, cannot add new event.\n");
        return;
    }
    log->events[log->current_index++] = new_event;
}

void print_event_log(EventLog *log) {
    printf("Event Log:\n");
    for (int i = 0; i < log->current_index; i++) {
        printf("%s - %s\n", log->events[i].event, ctime(&log->events[i].timestamp));
    }
}

int main() {
    EventLog event_log;
    init_event_log(&event_log);

    add_event(&event_log, "Program started");

    int user_input;
    while (1) {
        printf("Enter 1 to add an event or any other key to exit: ");
        scanf("%d", &user_input);
        if (user_input == 1) {
            char event_str[MAX_EVENT_LENGTH];
            printf("Enter the event: ");
            scanf("%s", event_str);
            add_event(&event_log, event_str);
        } else {
            break;
        }
    }

    print_event_log(&event_log);

    return 0;
}