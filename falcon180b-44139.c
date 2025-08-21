//Falcon-180B DATASET v1.0 Category: System event logger ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000

typedef struct {
    char event_type[20];
    char event_description[100];
    time_t event_time;
} Event;

FILE *event_log_file;
int event_count = 0;

void log_event(char *event_type, char *event_description) {
    if (event_count == MAX_EVENTS) {
        printf("Event log is full, cannot log new events.\n");
        return;
    }

    Event event;
    strcpy(event.event_type, event_type);
    strcpy(event.event_description, event_description);
    event.event_time = time(NULL);

    fprintf(event_log_file, "Event Type: %s\nEvent Description: %s\nEvent Time: %s", event.event_type, event.event_description, ctime(&event.event_time));
    fflush(event_log_file);

    event_count++;
}

void print_event_log() {
    rewind(event_log_file);

    while (!feof(event_log_file)) {
        Event event;
        fscanf(event_log_file, "Event Type: %s\nEvent Description: %s\nEvent Time: %s", event.event_type, event.event_description, event.event_time);

        printf("Event Type: %s\nEvent Description: %s\nEvent Time: %s", event.event_type, event.event_description, ctime(&event.event_time));
    }

    fclose(event_log_file);
}

int main() {
    event_log_file = fopen("event_log.txt", "w");

    if (event_log_file == NULL) {
        printf("Cannot open event log file.\n");
        return 1;
    }

    log_event("System Start", "Program started");

    int choice;
    while (1) {
        printf("\nEvent Logger Menu:\n");
        printf("1. Log Event\n2. Print Event Log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter event type: ");
            char event_type[20];
            scanf("%s", event_type);

            printf("Enter event description: ");
            char event_description[100];
            scanf("%s", event_description);

            log_event(event_type, event_description);
            break;

        case 2:
            print_event_log();
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}