//Falcon-180B DATASET v1.0 Category: System event logger ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/time.h>

#define MAX_EVENT_SIZE 1000
#define MAX_EVENTS 100

typedef struct event_t {
    time_t timestamp;
    char message[MAX_EVENT_SIZE];
} event_t;

event_t events[MAX_EVENTS];
int event_count = 0;

void add_event(char* message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full!\n");
        return;
    }

    event_t* event = &events[event_count];
    event->timestamp = time(NULL);
    strncpy(event->message, message, MAX_EVENT_SIZE);
    event_count++;
}

void log_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        event_t* event = &events[i];
        struct tm* tm = localtime(&event->timestamp);
        printf("%02d:%02d:%02d - %s\n", tm->tm_hour, tm->tm_min, tm->tm_sec, event->message);
    }
}

int main() {
    add_event("Program started");

    int choice;
    do {
        printf("Enter choice:\n1. Add event\n2. Log events\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[MAX_EVENT_SIZE];
                printf("Enter message: ");
                scanf("%s", message);
                add_event(message);
                break;
            case 2:
                log_events();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 3);

    return 0;
}