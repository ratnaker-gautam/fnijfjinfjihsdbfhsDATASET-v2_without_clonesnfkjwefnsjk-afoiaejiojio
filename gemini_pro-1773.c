//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_EVENTS 1024
#define MAX_EVENT_SIZE 1024

typedef struct {
    time_t timestamp;
    char message[MAX_EVENT_SIZE];
} event_t;

typedef struct {
    int fd;
    event_t events[MAX_EVENTS];
    int num_events;
} event_logger_t;

event_logger_t *event_logger_init(const char *filename) {
    event_logger_t *logger = malloc(sizeof(event_logger_t));
    if (!logger) {
        return NULL;
    }

    logger->fd = open(filename, O_WRONLY | O_APPEND | O_CREAT, 0644);
    if (logger->fd < 0) {
        free(logger);
        return NULL;
    }

    logger->num_events = 0;

    return logger;
}

void event_logger_destroy(event_logger_t *logger) {
    if (!logger) {
        return;
    }

    close(logger->fd);
    free(logger);
}

int event_logger_log(event_logger_t *logger, const char *message) {
    if (!logger || !message) {
        return -1;
    }

    if (logger->num_events >= MAX_EVENTS) {
        return -1;
    }

    event_t *event = &logger->events[logger->num_events++];

    event->timestamp = time(NULL);
    strncpy(event->message, message, MAX_EVENT_SIZE - 1);

    return 0;
}

int event_logger_flush(event_logger_t *logger) {
    if (!logger) {
        return -1;
    }

    int num_bytes = write(logger->fd, logger->events, logger->num_events * sizeof(event_t));
    if (num_bytes < 0) {
        return -1;
    }

    logger->num_events = 0;

    return num_bytes;
}

int main() {
    event_logger_t *logger = event_logger_init("events.log");
    if (!logger) {
        perror("event_logger_init");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < 100; i++) {
        char message[MAX_EVENT_SIZE];
        snprintf(message, MAX_EVENT_SIZE, "Event %d", i);
        event_logger_log(logger, message);
    }

    event_logger_flush(logger);
    event_logger_destroy(logger);

    return EXIT_SUCCESS;
}