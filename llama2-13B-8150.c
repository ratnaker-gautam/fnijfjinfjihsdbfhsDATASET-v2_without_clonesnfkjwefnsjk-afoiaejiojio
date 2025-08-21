//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <math.h>

#define BUFFER_SIZE (1024 * 1024)
#define EVENT_SIZE (1024)

typedef struct {
    int timestamp;
    char message[EVENT_SIZE];
} event_t;

typedef struct {
    event_t events[BUFFER_SIZE];
    size_t head, tail;
} buffer_t;

void init_buffer(buffer_t *buffer) {
    memset(buffer, 0, sizeof(buffer_t));
}

void add_event(buffer_t *buffer, int timestamp, const char *message) {
    event_t *event = &buffer->events[buffer->tail];
    event->timestamp = timestamp;
    strcpy(event->message, message);
    buffer->tail = (buffer->tail + 1) % BUFFER_SIZE;
}

void print_buffer(buffer_t *buffer) {
    size_t i;
    for (i = 0; i < BUFFER_SIZE; i++) {
        event_t *event = &buffer->events[i];
        printf("%d %s\n", event->timestamp, event->message);
    }
}

void calculate_stats(buffer_t *buffer) {
    size_t i, j;
    int sum_timestamp = 0;
    int sum_message_len = 0;
    int avg_message_len = 0;
    int avg_timestamp = 0;

    for (i = 0; i < BUFFER_SIZE; i++) {
        event_t *event = &buffer->events[i];
        sum_timestamp += event->timestamp;
        sum_message_len += strlen(event->message);
        avg_message_len = (sum_message_len / BUFFER_SIZE) / 100;
        avg_timestamp = (sum_timestamp / BUFFER_SIZE) / 100;
    }

    printf("Stats: avg_timestamp = %d, avg_message_len = %d\n", avg_timestamp, avg_message_len);
}

int main() {
    buffer_t buffer;
    init_buffer(&buffer);

    // generate some events
    int timestamp = 100;
    char message[] = "Hello, world!";
    add_event(&buffer, timestamp, message);
    timestamp = 200;
    message[0] = 'A';
    message[1] = 'B';
    message[2] = 'C';
    add_event(&buffer, timestamp, message);
    timestamp = 300;
    message[0] = 'D';
    message[1] = 'E';
    message[2] = 'F';
    add_event(&buffer, timestamp, message);

    // print the buffer
    print_buffer(&buffer);

    // calculate stats
    calculate_stats(&buffer);

    return 0;
}