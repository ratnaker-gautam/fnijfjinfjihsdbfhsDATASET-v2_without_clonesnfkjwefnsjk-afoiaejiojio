//Falcon-180B DATASET v1.0 Category: System event logger ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100

typedef struct {
    int type;
    char message[100];
    time_t timestamp;
} Event;

void log_event(int type, char* message) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp[20];
    strftime(timestamp, 20, "%Y-%m-%d %H:%M:%S", tm);

    Event event;
    event.type = type;
    strcpy(event.message, message);
    event.timestamp = now;

    printf("Event logged: %s (%d)\n", timestamp, type);
}

void process_events(int count, Event* events) {
    if (count == 0) {
        return;
    }

    printf("Processing events...\n");

    for (int i = 0; i < count; i++) {
        printf("Event %d: %s (%d)\n", i, events[i].message, events[i].type);
    }

    process_events(count - 1, events);
}

int main() {
    Event events[MAX_EVENTS];
    int event_count = 0;

    srand(time(NULL));
    int random_type = rand() % 3;

    while (event_count < MAX_EVENTS) {
        char message[100];
        switch (random_type) {
            case 0:
                sprintf(message, "Info: System started at %s", ctime(&event_count));
                break;
            case 1:
                sprintf(message, "Warning: CPU usage exceeds 50% at %s", ctime(&event_count));
                break;
            case 2:
                sprintf(message, "Error: Memory allocation failed at %s", ctime(&event_count));
                break;
        }

        log_event(random_type, message);
        strcpy(events[event_count].message, message);
        events[event_count].type = random_type;
        event_count++;
    }

    process_events(event_count, events);

    return 0;
}