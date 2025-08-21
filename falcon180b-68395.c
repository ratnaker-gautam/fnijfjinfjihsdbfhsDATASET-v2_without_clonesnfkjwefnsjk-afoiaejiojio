//Falcon-180B DATASET v1.0 Category: System event logger ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 100
#define MAX_EVENT_SIZE 50

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} event_t;

typedef struct {
    event_t logs[MAX_LOG_SIZE];
    int current_index;
} logger_t;

void init_logger(logger_t* logger) {
    logger->current_index = 0;
}

void log_event(logger_t* logger, const char* event) {
    if (logger->current_index >= MAX_LOG_SIZE) {
        printf("Error: Log is full.\n");
        return;
    }

    strncpy(logger->logs[logger->current_index].event, event, MAX_EVENT_SIZE);
    logger->logs[logger->current_index].timestamp = time(NULL);
    logger->current_index++;
}

void print_log(logger_t* logger) {
    for (int i = 0; i < logger->current_index; i++) {
        printf("%s - %ld\n", logger->logs[i].event, logger->logs[i].timestamp);
    }
}

int main() {
    logger_t logger;
    init_logger(&logger);

    log_event(&logger, "Program started");
    sleep(1);

    log_event(&logger, "First event");
    sleep(2);

    log_event(&logger, "Second event");
    sleep(3);

    print_log(&logger);

    return 0;
}