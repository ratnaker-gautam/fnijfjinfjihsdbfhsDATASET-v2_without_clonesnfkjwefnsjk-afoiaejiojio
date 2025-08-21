//Falcon-180B DATASET v1.0 Category: System event logger ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "event_log.txt"

typedef struct {
    time_t timestamp;
    char event[100];
} LogEntry;

int log_count = 0;
LogEntry log_entries[MAX_LOG_ENTRIES];

void log_event(char* event) {
    if (log_count >= MAX_LOG_ENTRIES) {
        printf("Log full. Cannot log event: %s\n", event);
        return;
    }

    time_t now = time(NULL);
    strftime(log_entries[log_count].event, 100, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcat(log_entries[log_count].event, " ");
    strcat(log_entries[log_count].event, event);
    log_entries[log_count].timestamp = now;
    log_count++;
}

void print_log() {
    if (log_count == 0) {
        printf("No events logged.\n");
        return;
    }

    printf("Event log:\n");
    printf("Timestamp\tEvent\n");
    for (int i = 0; i < log_count; i++) {
        printf("%ld\t%s\n", log_entries[i].timestamp, log_entries[i].event);
    }
}

int main() {
    log_event("Program started");

    int choice;
    while (1) {
        printf("Choose an option:\n");
        printf("1. Log event\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[100];
                printf("Enter event to log:\n");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                print_log();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid option.\n");
        }
    }

    return 0;
}