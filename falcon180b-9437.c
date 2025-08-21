//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024
#define EVENT_BUFFER_SIZE 1024
#define EVENT_THRESHOLD 10

typedef struct {
    time_t timestamp;
    char event[MAX_EVENT_SIZE];
} Event;

typedef struct {
    Event events[EVENT_BUFFER_SIZE];
    int num_events;
} EventBuffer;

void init_event_buffer(EventBuffer *buffer) {
    buffer->num_events = 0;
}

void add_event(EventBuffer *buffer, const char *event) {
    Event new_event;
    strncpy(new_event.event, event, MAX_EVENT_SIZE);
    new_event.timestamp = time(NULL);
    memcpy(&buffer->events[buffer->num_events++], &new_event, sizeof(Event));
}

void print_events(EventBuffer *buffer) {
    for (int i = 0; i < buffer->num_events; i++) {
        printf("%s\n", buffer->events[i].event);
    }
}

int main() {
    EventBuffer buffer;
    init_event_buffer(&buffer);

    int num_events = 0;
    while (num_events < EVENT_THRESHOLD) {
        char event[MAX_EVENT_SIZE];
        printf("Enter event (%d/%d): ", num_events + 1, EVENT_THRESHOLD);
        fgets(event, MAX_EVENT_SIZE, stdin);
        add_event(&buffer, event);
        num_events++;
    }

    printf("Detected intrusion!\n");
    print_events(&buffer);

    return 0;
}