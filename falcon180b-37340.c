//Falcon-180B DATASET v1.0 Category: System event logger ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_LENGTH 256
#define MAX_EVENTS 1000

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

FILE *event_log_file;
int event_count = 0;

void log_event(const char *event) {
    if (event_log_file == NULL) {
        event_log_file = fopen("event_log.txt", "w");
        if (event_log_file == NULL) {
            printf("Error opening event log file.\n");
            exit(1);
        }
    }

    Event event_data;
    strncpy(event_data.event, event, MAX_EVENT_LENGTH);
    event_data.timestamp = time(NULL);

    if (event_count >= MAX_EVENTS) {
        fprintf(event_log_file, "Event log is full.\n");
        fclose(event_log_file);
        event_log_file = NULL;
        exit(1);
    }

    fprintf(event_log_file, "%s\t%ld\n", event_data.event, event_data.timestamp);
    event_count++;
}

int main() {
    event_log_file = fopen("event_log.txt", "a");

    log_event("Program started");

    int choice;
    do {
        printf("\n");
        printf("1. Log an event\n");
        printf("2. View event log\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the event to log: ");
                char event[MAX_EVENT_LENGTH];
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                if (event_log_file == NULL) {
                    printf("No events have been logged yet.\n");
                } else {
                    rewind(event_log_file);
                    while (fgets(event, MAX_EVENT_LENGTH, event_log_file)!= NULL) {
                        printf("%s", event);
                    }
                }
                break;
            case 3:
                fclose(event_log_file);
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}