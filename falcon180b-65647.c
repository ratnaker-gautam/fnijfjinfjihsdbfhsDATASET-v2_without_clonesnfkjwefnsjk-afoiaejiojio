//Falcon-180B DATASET v1.0 Category: System event logger ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_EVENT_SIZE 100

typedef struct event_t {
    char type[MAX_EVENT_SIZE];
    char description[MAX_EVENT_SIZE];
    time_t timestamp;
} event_t;

typedef struct log_t {
    event_t events[MAX_LOG_SIZE];
    int num_events;
} log_t;

void log_event(log_t* log, const char* type, const char* description) {
    event_t event;
    strncpy(event.type, type, MAX_EVENT_SIZE);
    strncpy(event.description, description, MAX_EVENT_SIZE);
    event.timestamp = time(NULL);

    if (log->num_events >= MAX_LOG_SIZE) {
        return;
    }

    log->events[log->num_events++] = event;
}

void print_log(const log_t* log) {
    for (int i = 0; i < log->num_events; ++i) {
        const event_t* event = &log->events[i];
        printf("%s: %s - %s\n", ctime(&event->timestamp), event->type, event->description);
    }
}

int main() {
    log_t log;
    log.num_events = 0;

    log_event(&log, "INFO", "Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log INFO event\n");
        printf("2. Log WARNING event\n");
        printf("3. Log ERROR event\n");
        printf("4. Print log\n");
        printf("5. Exit\n");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                log_event(&log, "INFO", "INFO event logged");
                break;
            case 2:
                log_event(&log, "WARNING", "WARNING event logged");
                break;
            case 3:
                log_event(&log, "ERROR", "ERROR event logged");
                break;
            case 4:
                print_log(&log);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 5);

    return 0;
}