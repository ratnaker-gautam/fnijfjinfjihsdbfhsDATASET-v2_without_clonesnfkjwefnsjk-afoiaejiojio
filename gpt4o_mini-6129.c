//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LENGTH 1024
#define MAX_LOG_ENTRIES 100

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_LENGTH];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logIndex = 0;

void logMessage(const char *message) {
    if (logIndex < MAX_LOG_ENTRIES) {
        logEntries[logIndex].timestamp = time(NULL);
        strncpy(logEntries[logIndex].message, message, MAX_LOG_LENGTH - 1);
        logEntries[logIndex].message[MAX_LOG_LENGTH - 1] = '\0'; // Null-terminate
        logIndex++;
    } else {
        printf("Log capacity reached. Cannot log more messages.\n");
    }
}

void printLog() {
    printf("=== Log Entries ===\n");
    for (int i = 0; i < logIndex; i++) {
        char buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&logEntries[i].timestamp);
        strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        printf("[%s] %s\n", buffer, logEntries[i].message);
    }
    printf("===================\n");
}

void readLogFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file: %s\n", filename);
        return;
    }

    char line[MAX_LOG_LENGTH];
    while (fgets(line, sizeof(line), file) && logIndex < MAX_LOG_ENTRIES) {
        // Assuming the log file follows: "YYYY-MM-DD HH:MM:SS message"
        struct tm tm_info;
        if (sscanf(line, "%d-%d-%d %d:%d:%d %[^\n]", 
                   &tm_info.tm_year, &tm_info.tm_mon, &tm_info.tm_mday,
                   &tm_info.tm_hour, &tm_info.tm_min, &tm_info.tm_sec, 
                   logEntries[logIndex].message) == 7) {
            tm_info.tm_year -= 1900; // Adjust for years since 1900
            tm_info.tm_mon -= 1; // Adjust for months since January
            logEntries[logIndex].timestamp = mktime(&tm_info);
            logIndex++;
        }
    }
    fclose(file);
}

void writeLogToFile(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open log file for writing: %s\n", filename);
        return;
    }

    for (int i = 0; i < logIndex; i++) {
        char buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&logEntries[i].timestamp);
        strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(file, "%s %s\n", buffer, logEntries[i].message);
    }
    fclose(file);
}

int main() {
    printf("Log Analysis Program\n");
    printf("====================\n");

    // Log messages manually
    logMessage("Application started");
    logMessage("Connecting to database...");
    logMessage("Database connection successful");
    logMessage("Fetching user data...");
    logMessage("User data fetched successfully");
    logMessage("Processing data...");
    logMessage("Data processed successfully");
    logMessage("Application completed successfully");

    printLog();

    // Read log from a file
    readLogFromFile("test_log.txt");
    printLog();

    // Write the current log to a file
    writeLogToFile("output_log.txt");

    return 0;
}