//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

// Structure to hold log information
typedef struct {
    char timestamp[20];
    char level[10];
    char message[200];
} LogEntry;

// Function prototypes
void readLogs(const char *filePath);
void parseLogLine(char *line, LogEntry *entry);
void displayLogEntry(const LogEntry *entry);

int main(int argc, char *argv[]) {
    // Ensure the user provided a log file path
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <log_file_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *logFilePath = argv[1];
    readLogs(logFilePath);

    return EXIT_SUCCESS;
}

void readLogs(const char *filePath) {
    FILE *file = fopen(filePath, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    LogEntry entry;
    
    // Read the log file line by line
    while (fgets(line, sizeof(line), file) != NULL) {
        parseLogLine(line, &entry);
        displayLogEntry(&entry);
    }

    fclose(file);
}

void parseLogLine(char *line, LogEntry *entry) {
    // Tokenize the log line into timestamp, log level, and message
    sscanf(line, "%19s %9s %[^\n]", entry->timestamp, entry->level, entry->message);
}

void displayLogEntry(const LogEntry *entry) {
    // Display the log entry in a formatted manner
    printf("Timestamp: %s | Level: %s | Message: %s\n", 
            entry->timestamp, entry->level, entry->message);
}

// Function to count log entries of a specific level
int countLogLevelOccurrences(const char *filePath, const char *level) {
    FILE *file = fopen(filePath, "r");
    int count = 0;

    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        LogEntry entry;
        parseLogLine(line, &entry);
        if (strcmp(entry.level, level) == 0) {
            count++;
        }
    }

    fclose(file);
    return count;
}

// Function to filter logs by severity level
void filterLogsByLevel(const char *filePath, const char *level) {
    FILE *file = fopen(filePath, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    LogEntry entry;

    printf("Filtering logs for level: %s\n", level);
    
    while (fgets(line, sizeof(line), file) != NULL) {
        parseLogLine(line, &entry);
        if (strcmp(entry.level, level) == 0) {
            displayLogEntry(&entry);
        }
    }

    fclose(file);
}

// Function to find and display logs containing specific keywords
void searchLogsForKeyword(const char *filePath, const char *keyword) {
    FILE *file = fopen(filePath, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    LogEntry entry;

    printf("Searching logs for keyword: %s\n", keyword);
    
    while (fgets(line, sizeof(line), file) != NULL) {
        parseLogLine(line, &entry);
        if (strstr(entry.message, keyword) != NULL) {
            displayLogEntry(&entry);
        }
    }

    fclose(file);
}

// Function to aggregate log counts by level
void aggregateLogLevels(const char *filePath) {
    const char *levels[] = { "DEBUG", "INFO", "WARN", "ERROR", "FATAL" };
    int levelCounts[5] = {0};

    for (int i = 0; i < 5; ++i) {
        levelCounts[i] = countLogLevelOccurrences(filePath, levels[i]);
    }

    printf("Log Level Aggregation:\n");
    for (int i = 0; i < 5; ++i) {
        printf("%s: %d\n", levels[i], levelCounts[i]);
    }
}