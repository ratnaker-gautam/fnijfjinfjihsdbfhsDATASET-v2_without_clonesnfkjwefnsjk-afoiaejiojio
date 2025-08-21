//Falcon-180B DATASET v1.0 Category: System event logger ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "system_log.txt"

typedef struct {
    char event[100];
    time_t timestamp;
} LogEntry;

void log_event(char* event) {
    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    LogEntry entry = {
       .event = event,
       .timestamp = time(NULL)
    };

    fwrite(&entry, sizeof(LogEntry), 1, log_file);
    fclose(log_file);
}

void print_log() {
    FILE* log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return;
    }

    LogEntry entry;
    int count = 0;
    while (fread(&entry, sizeof(LogEntry), 1, log_file) == 1 && count < MAX_LOG_ENTRIES) {
        printf("%s - %s\n", entry.event, ctime(&entry.timestamp));
        count++;
    }

    fclose(log_file);
}

int main() {
    log_event("System started");

    int choice;
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Log event\n");
        printf("2. Print log\n");
        printf("3. Exit\n");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[100];
                printf("Enter event: ");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                print_log();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}