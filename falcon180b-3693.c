//Falcon-180B DATASET v1.0 Category: System event logger ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define EVENT_LOG_FILE "event_log.txt"
#define MAX_EVENT_SIZE 1024

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* event) {
    FILE* log_file = fopen(EVENT_LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: Could not open event log file.\n");
        return;
    }

    time_t now = time(NULL);
    Event event_data = {.event = event,.timestamp = now };
    fwrite(&event_data, sizeof(Event), 1, log_file);

    fclose(log_file);
}

void print_event_log() {
    FILE* log_file = fopen(EVENT_LOG_FILE, "r");
    if (log_file == NULL) {
        printf("Error: Could not open event log file.\n");
        return;
    }

    Event event_data;
    while (fread(&event_data, sizeof(Event), 1, log_file) == 1) {
        printf("%s - %s\n", ctime(&event_data.timestamp), event_data.event);
    }

    fclose(log_file);
}

int main() {
    log_event("Program started.");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[MAX_EVENT_SIZE];
                printf("Enter event to log:\n");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                print_event_log();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}