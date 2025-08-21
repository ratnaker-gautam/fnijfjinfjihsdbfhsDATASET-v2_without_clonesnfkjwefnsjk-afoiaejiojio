//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100
#define MAX_LOG_LENGTH 1000

struct event {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
};

struct log {
    int num_events;
    struct event events[MAX_EVENTS];
};

void add_event(struct log *log, char *message) {
    if (log->num_events >= MAX_EVENTS) {
        printf("Error: Event log is full.\n");
        return;
    }

    strncpy(log->events[log->num_events].message, message, MAX_EVENT_LENGTH);
    log->events[log->num_events].timestamp = time(NULL);
    log->num_events++;
}

void print_log(struct log *log) {
    printf("Event log:\n");
    for (int i = 0; i < log->num_events; i++) {
        printf("%s - %s\n", ctime(&log->events[i].timestamp), log->events[i].message);
    }
}

int main() {
    struct log log;
    memset(&log, 0, sizeof(struct log));

    add_event(&log, "Program started.");

    int choice;
    while (1) {
        printf("\n1. Add event\n2. Print log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[MAX_EVENT_LENGTH];
                printf("Enter event message: ");
                scanf("%s", message);
                add_event(&log, message);
                break;
            case 2:
                print_log(&log);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}