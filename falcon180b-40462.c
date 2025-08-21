//Falcon-180B DATASET v1.0 Category: System event logger ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 256

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int logIndex = 0;

void logEvent(const char* message) {
    time_t now = time(NULL);
    strncpy(log[logIndex].message, message, MAX_LOG_ENTRY_LENGTH-1);
    log[logIndex].message[MAX_LOG_ENTRY_LENGTH-1] = '\0';
    log[logIndex].timestamp = now;
    logIndex = (logIndex + 1) % MAX_LOG_ENTRIES;
}

void printLog() {
    printf("Log:\n");
    for (int i = 0; i < MAX_LOG_ENTRIES; i++) {
        if (log[i].message[0] == '\0') {
            continue;
        }
        printf("%s (%ld)\n", log[i].message, log[i].timestamp);
    }
}

int main() {
    logEvent("Program started");
    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter event message: ");
                char message[MAX_LOG_ENTRY_LENGTH];
                scanf("%s", message);
                logEvent(message);
                break;
            case 2:
                printLog();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 3);
    return 0;
}