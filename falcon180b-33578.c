//Falcon-180B DATASET v1.0 Category: System event logger ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_BUFFER_SIZE 1024

typedef struct {
    char *message;
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char *message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer is full\n");
        return;
    }

    events[event_count].message = strdup(message);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void print_events() {
    printf("-----------------------------\n");
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s\n", events[i].message, ctime(&events[i].timestamp));
    }
    printf("-----------------------------\n");
}

int main() {
    log_event("Program started");

    int choice;
    while (1) {
        printf("Enter your choice:\n1. Log an event\n2. Print event log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[EVENT_BUFFER_SIZE];
                printf("Enter the event message:\n");
                fgets(message, EVENT_BUFFER_SIZE, stdin);
                log_event(message);
                break;
            case 2:
                print_events();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}