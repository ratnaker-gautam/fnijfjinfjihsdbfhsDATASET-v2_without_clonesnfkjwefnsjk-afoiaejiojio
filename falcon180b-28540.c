//Falcon-180B DATASET v1.0 Category: System event logger ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_ENTRIES 100

typedef struct {
    char event_type[20];
    char event_description[100];
    time_t timestamp;
} LogEntry;

FILE *log_file;
int num_entries = 0;

void init_log() {
    log_file = fopen(LOG_FILE, "w");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
}

void log_event(char *event_type, char *event_description) {
    if (num_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full.\n");
        return;
    }

    struct tm timestamp;
    time_t now = time(NULL);
    localtime_r(&now, &timestamp);

    LogEntry entry = {
       .event_type = event_type,
       .event_description = event_description,
       .timestamp = now
    };

    fprintf(log_file, "%s - %s (%d)\n", ctime(&now), event_description, num_entries + 1);
    fwrite(&entry, sizeof(LogEntry), 1, log_file);
    num_entries++;
}

void print_log() {
    rewind(log_file);
    printf("Log:\n");
    while (!feof(log_file)) {
        LogEntry entry;
        fread(&entry, sizeof(LogEntry), 1, log_file);
        printf("%s - %s (%d)\n", ctime(&entry.timestamp), entry.event_description, entry.timestamp);
    }
}

int main() {
    init_log();

    log_event("Startup", "Program started");
    log_event("Info", "Initialized log file");

    int choice;
    do {
        printf("\nChoose an action:\n");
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
                print_log();
                break;
            case 3:
                fclose(log_file);
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}