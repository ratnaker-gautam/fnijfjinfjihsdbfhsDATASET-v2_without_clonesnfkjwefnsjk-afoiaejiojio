//Falcon-180B DATASET v1.0 Category: System event logger ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "event_log.txt"

typedef struct {
    char event_type[20];
    char message[80];
    time_t timestamp;
} LogEntry;

void log_event(char *event_type, char *message) {
    LogEntry entry;
    strcpy(entry.event_type, event_type);
    strcpy(entry.message, message);
    time(&entry.timestamp);

    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    fprintf(log_file, "Timestamp: %s\nEvent Type: %s\nMessage: %s\n\n", ctime(&entry.timestamp), entry.event_type, entry.message);
    fclose(log_file);
}

int main() {
    int choice;

    do {
        printf("Event Logger Menu:\n");
        printf("1. Log an event\n");
        printf("2. View log file\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char event_type[20];
            char message[80];
            printf("Enter event type: ");
            scanf("%s", event_type);
            printf("Enter message: ");
            scanf("%s", message);
            log_event(event_type, message);
            break;

        case 2:
            system("cat " LOG_FILE);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}