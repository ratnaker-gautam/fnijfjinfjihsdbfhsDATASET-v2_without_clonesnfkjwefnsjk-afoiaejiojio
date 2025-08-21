//Falcon-180B DATASET v1.0 Category: System event logger ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_EVENT_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100
#define MAX_NUM_EVENTS 1000
#define MAX_NUM_LOGGERS 10

typedef struct {
    char event_type[MAX_EVENT_LENGTH];
    char event_details[MAX_EVENT_LENGTH];
    time_t event_time;
} Event;

typedef struct {
    FILE *file_pointer;
    char file_name[MAX_FILE_NAME_LENGTH];
    int num_events;
} Logger;

void initialize_event(Event *event) {
    strcpy(event->event_type, "");
    strcpy(event->event_details, "");
    event->event_time = time(NULL);
}

void initialize_logger(Logger *logger) {
    strcpy(logger->file_name, "");
    logger->file_pointer = NULL;
    logger->num_events = 0;
}

int create_logger(Logger *logger, char *file_name) {
    if (logger->file_pointer!= NULL) {
        return -1;
    }

    strcpy(logger->file_name, file_name);
    logger->file_pointer = fopen(file_name, "a");

    if (logger->file_pointer == NULL) {
        return -1;
    }

    logger->num_events = 0;
    return 0;
}

int log_event(Logger *logger, Event *event) {
    if (logger->file_pointer == NULL) {
        return -1;
    }

    fprintf(logger->file_pointer, "%s %s %ld\n", event->event_type, event->event_details, event->event_time);
    logger->num_events++;

    return 0;
}

int close_logger(Logger *logger) {
    fclose(logger->file_pointer);
    logger->file_pointer = NULL;
    logger->num_events = 0;

    return 0;
}

int main() {
    Logger logger1;
    Logger logger2;
    Event event1;
    Event event2;

    initialize_logger(&logger1);
    initialize_logger(&logger2);

    create_logger(&logger1, "event1.log");
    create_logger(&logger2, "event2.log");

    initialize_event(&event1);
    initialize_event(&event2);

    strcpy(event1.event_type, "Login");
    strcpy(event1.event_details, "User logged in successfully");
    log_event(&logger1, &event1);

    strcpy(event2.event_type, "Logout");
    strcpy(event2.event_details, "User logged out successfully");
    log_event(&logger2, &event2);

    close_logger(&logger1);
    close_logger(&logger2);

    return 0;
}