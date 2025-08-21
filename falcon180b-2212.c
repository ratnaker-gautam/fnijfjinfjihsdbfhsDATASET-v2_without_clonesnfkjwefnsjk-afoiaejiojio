//Falcon-180B DATASET v1.0 Category: System event logger ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 256

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

FILE *logFile;
char logFilePath[256];
int logFileSize = 0;
int nextLogEntryIndex = 0;
LogEntry logEntries[MAX_LOG_ENTRIES];

void initializeLogFile() {
    strcpy(logFilePath, "event_log.txt");
    logFile = fopen(logFilePath, "w");
    if (logFile == NULL) {
        printf("Error opening log file\n");
        exit(1);
    }
}

int writeLogEntry(const char *message) {
    LogEntry entry;
    strncpy(entry.message, message, MAX_LOG_ENTRY_LENGTH - 1);
    entry.message[MAX_LOG_ENTRY_LENGTH - 1] = '\0';
    entry.timestamp = time(NULL);

    if (nextLogEntryIndex >= MAX_LOG_ENTRIES) {
        nextLogEntryIndex = 0;
    }

    fseek(logFile, 0, SEEK_END);
    fwrite(&entry, sizeof(LogEntry), 1, logFile);
    fclose(logFile);
    fopen(logFilePath, "a");

    logFileSize++;
    return 0;
}

void printLogEntries() {
    fseek(logFile, 0, SEEK_END);
    rewind(logFile);

    int i;
    for (i = 0; i < logFileSize; i++) {
        fread(&logEntries[i], sizeof(LogEntry), 1, logFile);
        printf("%s\n", logEntries[i].message);
    }
}

int main() {
    initializeLogFile();

    int choice;
    while (1) {
        printf("1. Write log entry\n2. Print log entries\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter log message: ");
            char message[MAX_LOG_ENTRY_LENGTH];
            fgets(message, MAX_LOG_ENTRY_LENGTH, stdin);
            writeLogEntry(message);
            break;
        case 2:
            printLogEntries();
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}