//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to hold log entry details
typedef struct {
    time_t timestamp;
    char logLevel[16];
    char message[256];
} LogEntry;

// Function to read log file entries line by line
int readLogFile(const char *filename, LogEntry *logEntries, int maxEntries) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        return 0;
    }
    
    int entryCount = 0;
    while (entryCount < maxEntries && fgets(logEntries[entryCount].message, sizeof(logEntries[entryCount].message), file)) {
        logEntries[entryCount].timestamp = time(NULL);
        
        // Simple parsing assuming log format: YYYY-MM-DD HH:mm:ss LOG_LEVEL Message
        sscanf(logEntries[entryCount].message, "%*s %*s %s %[^\n]", logEntries[entryCount].logLevel, logEntries[entryCount].message);
        
        entryCount++;
    }
    
    fclose(file);
    return entryCount;
}

// Function to display log entries
void displayLogEntries(const LogEntry *logEntries, int entryCount) {
    for (int i = 0; i < entryCount; i++) {
        char buffer[26];
        struct tm* tm_info;
        tm_info = localtime(&logEntries[i].timestamp);
        strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        
        printf("%s [%s]: %s\n", buffer, logEntries[i].logLevel, logEntries[i].message);
    }
}

// Function to filter log entries by log level
void filterLogEntriesByLevel(const LogEntry *logEntries, int entryCount, const char *level) {
    printf("\nFiltered Log Entries for Level: %s\n", level);
    for (int i = 0; i < entryCount; i++) {
        if (strcmp(logEntries[i].logLevel, level) == 0) {
            char buffer[26];
            struct tm* tm_info;

            tm_info = localtime(&logEntries[i].timestamp);
            strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
            
            printf("%s [%s]: %s\n", buffer, logEntries[i].logLevel, logEntries[i].message);
        }
    }
}

int main() {
    // Define maximum log entries to read
    const int MAX_LOG_ENTRIES = 100;

    // Create a log entry array
    LogEntry logEntries[MAX_LOG_ENTRIES];

    // Read the log file
    int entryCount = readLogFile("server.log", logEntries, MAX_LOG_ENTRIES);
    if (entryCount == 0) {
        printf("No log entries to display.\n");
        return 1;
    }

    // Display all log entries
    printf("All Log Entries:\n");
    displayLogEntries(logEntries, entryCount);

    // Filter log entries by level
    char logLevelToFilter[16];
    printf("\nEnter log level to filter (INFO, WARN, ERROR): ");
    scanf("%s", logLevelToFilter);
    filterLogEntriesByLevel(logEntries, entryCount, logLevelToFilter);
    
    return 0;
}