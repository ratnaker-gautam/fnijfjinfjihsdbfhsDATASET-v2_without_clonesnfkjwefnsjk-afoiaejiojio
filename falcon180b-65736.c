//Falcon-180B DATASET v1.0 Category: System event logger ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define EVENT_LOG_FILE "event.log"
#define MAX_EVENT_LENGTH 1000

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

void log_event(const char* event) {
    Event e;
    strncpy(e.event, event, MAX_EVENT_LENGTH);
    e.timestamp = time(NULL);

    FILE* log_file = fopen(EVENT_LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: could not open event log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s\t%ld\n", e.event, e.timestamp);
    fclose(log_file);
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. View event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char event[MAX_EVENT_LENGTH];
            printf("Enter event to log: ");
            scanf("%s", event);
            log_event(event);
            break;

        case 2:
            printf("\nEvent log:\n");
            FILE* log_file = fopen(EVENT_LOG_FILE, "r");
            if (log_file == NULL) {
                printf("No events logged yet.\n");
            } else {
                char line[MAX_EVENT_LENGTH + 20];
                while (fgets(line, sizeof(line), log_file)!= NULL) {
                    printf("%s", line);
                }
                fclose(log_file);
            }
            break;

        case 3:
            printf("Exiting program...\n");
            log_event("Program exited");
            exit(0);

        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}