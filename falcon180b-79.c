//Falcon-180B DATASET v1.0 Category: System event logger ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int log_count = 0;

void log_event(const char* message) {
    time_t now = time(NULL);

    if (log_count >= MAX_LOG_ENTRIES) {
        printf("Log is full. Discarding event.\n");
        return;
    }

    strncpy(log[log_count].message, message, MAX_LOG_ENTRY_LENGTH - 1);
    log[log_count].message[MAX_LOG_ENTRY_LENGTH - 1] = '\0';
    log[log_count].timestamp = now;

    log_count++;

    printf("Event logged: %s\n", message);
}

void print_log() {
    if (log_count == 0) {
        printf("Log is empty.\n");
        return;
    }

    printf("Log:\n");
    for (int i = 0; i < log_count; i++) {
        printf("%s (%ld)\n", log[i].message, log[i].timestamp);
    }
}

int main() {
    log_event("Program started");

    int choice;
    while (1) {
        printf("1. Log an event\n2. Print log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[MAX_LOG_ENTRY_LENGTH];
                printf("Enter message: ");
                scanf("%s", message);
                log_event(message);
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