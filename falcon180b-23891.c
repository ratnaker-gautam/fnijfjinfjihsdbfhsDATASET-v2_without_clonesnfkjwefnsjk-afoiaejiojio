//Falcon-180B DATASET v1.0 Category: System event logger ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_TYPE_ERROR 0
#define EVENT_TYPE_WARNING 1
#define EVENT_TYPE_INFO 2

typedef struct {
    time_t timestamp;
    int event_type;
    char message[100];
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(int event_type, char* message) {
    time_t now = time(NULL);
    Event new_event = {now, event_type, message};
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full, dropping event.\n");
        return;
    }
    events[event_count++] = new_event;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        Event event = events[i];
        printf("%s: %s\n", ctime(&event.timestamp), event.message);
    }
}

int main() {
    srand(time(NULL));
    int random_event_type = rand() % 3;

    while (1) {
        int event_type = random_event_type;
        char* message;

        if (event_type == EVENT_TYPE_ERROR) {
            message = "ERROR: Random error occurred!";
        } else if (event_type == EVENT_TYPE_WARNING) {
            message = "WARNING: Something might be wrong.";
        } else {
            message = "INFO: System is running smoothly.";
        }

        log_event(event_type, message);
        printf("%s\n", message);

        if (event_count >= MAX_EVENTS) {
            print_events();
            event_count = 0;
        }

        sleep(1);
    }

    return 0;
}