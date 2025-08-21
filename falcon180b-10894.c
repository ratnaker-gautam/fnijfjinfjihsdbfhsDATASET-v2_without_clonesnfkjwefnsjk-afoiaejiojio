//Falcon-180B DATASET v1.0 Category: System event logger ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event_log.txt"

typedef struct {
    char message[100];
    time_t timestamp;
} LogEntry;

void log_event(const char* message) {
    time_t now = time(NULL);
    LogEntry entry = {
       .message = message,
       .timestamp = now
    };

    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        fprintf(stderr, "Error: Could not open log file '%s' for writing.\n", LOG_FILE);
        exit(EXIT_FAILURE);
    }

    fprintf(log_file, "%s\t%ld\n", entry.message, entry.timestamp);
    fclose(log_file);
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. View log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[100];
                printf("Enter event message:\n");
                scanf("%s", message);
                log_event(message);
                break;
            case 2:
                system("cat " LOG_FILE);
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