//Falcon-180B DATASET v1.0 Category: System event logger ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "log.txt"
#define MAX_LOG_SIZE (1024 * 1024) // 1MB
#define MAX_EVENT_SIZE 512

typedef struct {
    time_t timestamp;
    char event[MAX_EVENT_SIZE];
} LogEntry;

FILE *logFile;
int logSize = 0;

void initLog() {
    logFile = fopen(LOG_FILE, "a");
    if (logFile == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }
}

void writeLogEntry(const char *event) {
    if (logSize >= MAX_LOG_SIZE) {
        printf("Warning: Log file reached maximum size. Old entries will be overwritten.\n");
    }

    time_t now = time(NULL);
    struct tm tm = *localtime(&now);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", &tm);

    LogEntry entry = {
       .timestamp = now,
       .event = strncpy(malloc(MAX_EVENT_SIZE), event, MAX_EVENT_SIZE - 1)
    };

    fprintf(logFile, "%s: %s\n", timestamp, entry.event);
    fflush(logFile);

    logSize += strlen(entry.event) + 2; // +2 for timestamp and newline
}

int main() {
    initLog();

    writeLogEntry("Program started");

    int choice;
    do {
        printf("\nChoose an action:\n");
        printf("1. Add event\n");
        printf("2. View log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char event[MAX_EVENT_SIZE];
            printf("Enter event: ");
            scanf("%s", event);
            writeLogEntry(event);
            break;

        case 2:
            rewind(logFile);
            while (fgets(event, sizeof(event), logFile)) {
                printf("%s\n", event);
            }
            break;

        case 3:
            fclose(logFile);
            printf("Program exited.\n");
            break;

        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}