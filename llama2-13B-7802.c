//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 1000
#define EVENT_SIZE 100

typedef struct {
    int timestamp;
    float temperature;
    char sensor[20];
} event_t;

typedef struct {
    event_t events[BUFFER_SIZE];
    int head;
    int tail;
} buffer_t;

void init_buffer(buffer_t *buffer) {
    buffer->head = 0;
    buffer->tail = 0;
}

void add_event(buffer_t *buffer, event_t event) {
    if (buffer->tail == BUFFER_SIZE) {
        // Circular buffer is full, wrap around to the beginning
        buffer->tail = 0;
    }
    buffer->events[buffer->tail++] = event;
}

void log_events(buffer_t *buffer) {
    int i;
    for (i = buffer->head; i < buffer->tail; i++) {
        printf("%d: %f %s\n", buffer->events[i].timestamp, buffer->events[i].temperature, buffer->events[i].sensor);
    }
    buffer->head = buffer->tail;
}

int main() {
    buffer_t buffer;
    init_buffer(&buffer);

    // Example events to log
    event_t event1 = {1423512345, 25.0, "Temperature sensor 1"};
    event_t event2 = {1423512346, 26.5, "Temperature sensor 2"};
    event_t event3 = {1423512347, 27.8, "Temperature sensor 3"};

    add_event(&buffer, event1);
    add_event(&buffer, event2);
    add_event(&buffer, event3);

    log_events(&buffer);

    return 0;
}