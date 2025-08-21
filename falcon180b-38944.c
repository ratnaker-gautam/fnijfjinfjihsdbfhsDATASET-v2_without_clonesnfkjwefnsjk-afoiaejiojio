//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_DATA_SIZE 1024

typedef struct {
    int type;
    char data[MAX_EVENT_DATA_SIZE];
} Event;

typedef struct {
    int size;
    Event events[MAX_EVENTS];
} EventQueue;

void enqueue_event(EventQueue* queue, int type, char* data) {
    Event event;
    event.type = type;
    strncpy(event.data, data, MAX_EVENT_DATA_SIZE);
    if (queue->size >= MAX_EVENTS) {
        printf("Event queue is full!\n");
        return;
    }
    queue->events[queue->size++] = event;
}

Event dequeue_event(EventQueue* queue) {
    if (queue->size == 0) {
        printf("Event queue is empty!\n");
        return (Event){0, ""};
    }
    return queue->events[--queue->size];
}

void process_events(EventQueue* queue) {
    while (queue->size > 0) {
        Event event = dequeue_event(queue);
        printf("Event type: %d, data: %s\n", event.type, event.data);
    }
}

int main() {
    EventQueue queue;
    queue.size = 0;

    enqueue_event(&queue, 1, "Event 1 data");
    enqueue_event(&queue, 2, "Event 2 data");
    enqueue_event(&queue, 3, "Event 3 data");

    process_events(&queue);

    return 0;
}