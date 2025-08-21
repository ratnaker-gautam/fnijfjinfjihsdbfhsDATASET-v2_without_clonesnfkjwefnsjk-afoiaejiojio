//Falcon-180B DATASET v1.0 Category: System event logger ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_SIZE 1000
#define MAX_EVENT_SIZE 256

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} LogEntry;

void log_event(const char* event) {
    FILE* log_file = fopen(LOG_FILE, "a");
    if (!log_file) {
        printf("Error: Could not open log file.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* tm_now = localtime(&now);
    char timestamp_str[64];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm_now);

    LogEntry entry = {.event = event,.timestamp = now };
    fprintf(log_file, "%s - %s\n", timestamp_str, event);
    fclose(log_file);
}

int main() {
    setbuf(stdout, NULL);

    log_event("Program started");

    int choice;
    do {
        printf("\nChoose an action:\n");
        printf("1. Log an event\n");
        printf("2. View log file\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char event[MAX_EVENT_SIZE];
            printf("Enter event to log: ");
            scanf("%s", event);
            log_event(event);
            break;
        case 2:
            system("less " LOG_FILE);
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