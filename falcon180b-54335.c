//Falcon-180B DATASET v1.0 Category: System event logger ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 128
#define MAX_LOG_SIZE 1000
#define MAX_LOG_EVENTS 10000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_LOG_EVENTS];
    int num_events;
} Log;

void log_event(Log *log, const char *event) {
    time_t now = time(NULL);
    strncpy(log->events[log->num_events].event, event, MAX_EVENT_SIZE);
    log->events[log->num_events].timestamp = now;
    log->num_events++;
}

void print_log(Log *log) {
    for (int i = 0; i < log->num_events; i++) {
        printf("%s - %s\n", log->events[i].event, ctime(&log->events[i].timestamp));
    }
}

int main() {
    Log log;
    memset(&log, 0, sizeof(Log));

    log_event(&log, "Program started");

    int choice;
    do {
        printf("\nEnter your choice:\n");
        printf("1. Log an event\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char event[MAX_EVENT_SIZE];
                printf("Enter event: ");
                scanf("%s", event);
                log_event(&log, event);
                break;
            }
            case 2: {
                print_log(&log);
                break;
            }
            case 3: {
                printf("Exiting...\n");
                break;
            }
            default: {
                printf("Invalid choice!\n");
            }
        }
    } while (choice!= 3);

    return 0;
}