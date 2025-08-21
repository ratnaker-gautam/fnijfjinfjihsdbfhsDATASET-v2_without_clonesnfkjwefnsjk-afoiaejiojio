//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000 // Maximum number of log entries
#define MAX_LOG_ENTRY_LENGTH 80 // Maximum length of each log entry

// Structure to store log entries
typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH]; // Log message
    int severity; // Severity level (1 = info, 2 = warning, 3 = error)
    time_t timestamp; // Timestamp of the log entry
} LogEntry;

// Function to initialize the log file
void initLogFile() {
    FILE* logFile;
    logFile = fopen("log.txt", "w");
    if (logFile == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }
    fclose(logFile);
}

// Function to write a log entry to the file
void writeLogEntry(LogEntry* entry) {
    FILE* logFile;
    logFile = fopen("log.txt", "a");
    if (logFile == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }

    fprintf(logFile, "%s - %d - %ld\n", entry->message, entry->severity, entry->timestamp);
    fclose(logFile);
}

// Function to parse the log file and display the entries
void parseLogFile() {
    FILE* logFile;
    char line[MAX_LOG_ENTRY_LENGTH];
    LogEntry entry;

    logFile = fopen("log.txt", "r");
    if (logFile == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LOG_ENTRY_LENGTH, logFile)!= NULL) {
        sscanf(line, "%s - %d - %ld", entry.message, &entry.severity, &entry.timestamp);
        printf("%s - %d - %s\n", entry.message, entry.severity, ctime(&entry.timestamp));
    }

    fclose(logFile);
}

int main() {
    initLogFile();

    // Write some log entries
    LogEntry entry1 = {"Hello, world!", 1, time(NULL)};
    writeLogEntry(&entry1);

    LogEntry entry2 = {"This is a warning.", 2, time(NULL)};
    writeLogEntry(&entry2);

    LogEntry entry3 = {"An error occurred.", 3, time(NULL)};
    writeLogEntry(&entry3);

    parseLogFile();

    return 0;
}