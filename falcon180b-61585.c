//Falcon-180B DATASET v1.0 Category: System event logger ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "event_log.txt"

typedef struct {
    char event_type[20];
    char event_description[100];
    time_t event_time;
} EventLogEntry;

void log_event(char* event_type, char* event_description) {
    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    EventLogEntry entry = {
       .event_type = event_type,
       .event_description = event_description,
       .event_time = time(NULL)
    };

    fwrite(&entry, sizeof(EventLogEntry), 1, log_file);
    fclose(log_file);
}

void print_log(FILE* log_file) {
    rewind(log_file);

    EventLogEntry entry;
    while (fread(&entry, sizeof(EventLogEntry), 1, log_file) == 1) {
        printf("%s - %s - %s\n", entry.event_type, entry.event_description, ctime(&entry.event_time));
    }
}

int main() {
    log_event("Program start", "Program started successfully");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char event_type[20];
            char event_description[100];
            printf("Enter event type: ");
            scanf("%s", event_type);
            printf("Enter event description: ");
            scanf("%s", event_description);
            log_event(event_type, event_description);
            break;

        case 2:
            FILE* log_file = fopen(LOG_FILE, "r");
            if (log_file == NULL) {
                printf("Error: Log file is empty.\n");
            } else {
                print_log(log_file);
                fclose(log_file);
            }
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice. Try again.\n");
        }
    } while (1);

    return 0;
}