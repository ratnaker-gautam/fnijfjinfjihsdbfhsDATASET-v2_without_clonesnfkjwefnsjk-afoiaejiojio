//Falcon-180B DATASET v1.0 Category: System event logger ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define EVENT_FILE "events.log"

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* event) {
    Event e;
    strncpy(e.event, event, MAX_EVENT_SIZE);
    e.timestamp = time(NULL);

    FILE* file = fopen(EVENT_FILE, "a");
    if (file == NULL) {
        printf("Error: Failed to open event file.\n");
        return;
    }

    fprintf(file, "%s - %ld\n", e.event, e.timestamp);
    fclose(file);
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
            case 1: {
                char event[MAX_EVENT_SIZE];
                printf("Enter event to log: ");
                scanf("%s", event);
                log_event(event);
                break;
            }
            case 2: {
                FILE* file = fopen(EVENT_FILE, "r");
                if (file == NULL) {
                    printf("Error: Event file is empty.\n");
                } else {
                    char event[MAX_EVENT_SIZE];
                    while (fscanf(file, "%s - %ld\n", event, NULL)!= EOF) {
                        printf("%s\n", event);
                    }
                    fclose(file);
                }
                break;
            }
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice!= 3);

    return 0;
}