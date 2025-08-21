//Falcon-180B DATASET v1.0 Category: System event logger ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 512

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int numLogEntries = 0;

void logMessage(const char* message) {
    if (numLogEntries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full!\n");
        return;
    }

    time_t now = time(NULL);
    strncpy(logEntries[numLogEntries].message, message, MAX_LOG_ENTRY_LENGTH);
    logEntries[numLogEntries].timestamp = now;
    numLogEntries++;
}

void printLog() {
    if (numLogEntries == 0) {
        printf("Log is empty!\n");
        return;
    }

    printf("Log:\n");
    for (int i = 0; i < numLogEntries; i++) {
        printf("%s - %s\n", ctime(&logEntries[i].timestamp), logEntries[i].message);
    }
}

int main() {
    logMessage("Starting program...");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log a message\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char message[MAX_LOG_ENTRY_LENGTH];
            printf("Enter message: ");
            scanf("%s", message);
            logMessage(message);
            break;
        case 2:
            printLog();
            break;
        case 3:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice!= 3);

    return 0;
}