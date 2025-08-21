//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_EVENTS 100

struct event {
    char *name;
    int severity;
    time_t timestamp;
};

struct event_queue {
    struct event events[MAX_EVENTS];
    int head;
    int tail;
};

void init_event_queue(struct event_queue *queue) {
    queue->head = 0;
    queue->tail = 0;
}

int add_event(struct event_queue *queue, struct event *event) {
    if ((queue->tail + 1) % MAX_EVENTS == queue->head) {
        return -1;
    }
    queue->events[queue->tail] = *event;
    queue->tail = (queue->tail + 1) % MAX_EVENTS;
    return 0;
}

struct event *get_event(struct event_queue *queue) {
    if (queue->head == queue->tail) {
        return NULL;
    }
    struct event *event = &queue->events[queue->head];
    queue->head = (queue->head + 1) % MAX_EVENTS;
    return event;
}

int main() {
    struct event_queue queue;
    init_event_queue(&queue);

    struct event event = {
        .name = "Login failure",
        .severity = 1,
        .timestamp = time(NULL),
    };
    add_event(&queue, &event);

    event = (struct event) {
        .name = "File access denied",
        .severity = 2,
        .timestamp = time(NULL),
    };
    add_event(&queue, &event);

    while (1) {
        struct event *event = get_event(&queue);
        if (event == NULL) {
            break;
        }
        printf("%s: %d: %s\n", event->name, event->severity, ctime(&event->timestamp));
    }

    return 0;
}