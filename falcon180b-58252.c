//Falcon-180B DATASET v1.0 Category: System event logger ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 100

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* message) {
    Event new_event;
    strncpy(new_event.message, message, MAX_EVENT_SIZE);
    new_event.timestamp = time(NULL);

    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file\n");
        exit(1);
    }

    fprintf(log_file, "%s - %ld\n", new_event.message, new_event.timestamp);
    fclose(log_file);
}

void print_event_log() {
    FILE* log_file = fopen("event_log.txt", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file\n");
        exit(1);
    }

    Event events[MAX_EVENTS];
    int num_events = 0;

    while (fscanf(log_file, "%s - %ld\n", events[num_events].message, &events[num_events].timestamp)!= EOF) {
        num_events++;
        if (num_events >= MAX_EVENTS) {
            break;
        }
    }

    fclose(log_file);

    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event_message[MAX_EVENT_SIZE];
                printf("Enter event message: ");
                scanf("%s", event_message);
                log_event(event_message);
                break;
            case 2:
                print_event_log();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 3);

    return 0;
}