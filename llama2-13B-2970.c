//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <assert.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENT_COUNT 100

typedef struct {
    char type;
    char data[MAX_EVENT_SIZE];
} event_t;

typedef struct {
    event_t events[MAX_EVENT_COUNT];
    int head;
    int tail;
} log_t;

void log_init(log_t *log) {
    log->head = 0;
    log->tail = 0;
}

void log_write(log_t *log, char type, const char *data) {
    event_t *event = &log->events[log->tail];
    event->type = type;
    strncpy(event->data, data, MAX_EVENT_SIZE);
    log->tail = (log->tail + 1) % MAX_EVENT_COUNT;
}

void log_flush(log_t *log) {
    char *buffer = NULL;
    size_t buffer_size = 0;

    for (int i = 0; i < log->tail; i++) {
        event_t *event = &log->events[i];
        buffer_size += strlen(event->data) + 1;
        buffer = realloc(buffer, buffer_size);
        if (buffer == NULL) {
            perror("realloc");
            exit(EXIT_FAILURE);
        }
        snprintf(buffer + buffer_size - strlen(event->data) - 1, 1, "%c%s\n", event->type, event->data);
    }

    if (buffer_size > 0) {
        write(STDOUT_FILENO, buffer, buffer_size);
        free(buffer);
    }
}

int main() {
    log_t log;

    log_init(&log);

    log_write(&log, 'I', "Hello, world!");
    log_write(&log, 'W', "This is a warning message!");
    log_write(&log, 'E', "Oh no, an error occurred!");

    log_flush(&log);

    return 0;
}