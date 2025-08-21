//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_SIZE 1024

typedef struct LogEntry {
    char timestamp[20];
    char level[10];
    char message[MAX_LOG_SIZE];
} LogEntry;

void parseLogEntry(char *line, LogEntry *entry) {
    // Assuming log format is: "[timestamp] [level] message"
    sscanf(line, "[%19[^]]] [%9[^]]] %[^\n]", entry->timestamp, entry->level, entry->message);
}

void analyzeLogs(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        return;
    }
    
    char line[MAX_LOG_SIZE];
    LogEntry entries[100]; // Array to hold logs
    int entryCount = 0;

    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '\n') continue; // Skip empty lines
        if (entryCount < 100) {
            parseLogEntry(line, &entries[entryCount]);
            entryCount++;
        }
    }
    fclose(file);

    // Start analyzing logs
    printf("Log Analysis Report:\n");
    printf("=====================\n");

    int infoCount = 0, warnCount = 0, errorCount = 0;
    
    for (int i = 0; i < entryCount; i++) {
        LogEntry entry = entries[i];
        if (strcasecmp(entry.level, "INFO") == 0) {
            infoCount++;
        } else if (strcasecmp(entry.level, "WARN") == 0) {
            warnCount++;
        } else if (strcasecmp(entry.level, "ERROR") == 0) {
            errorCount++;
        }
    }

    printf("Total INFO logs: %d\n", infoCount);
    printf("Total WARN logs: %d\n", warnCount);
    printf("Total ERROR logs: %d\n", errorCount);

    // Find latest error
    LogEntry lastError;
    int foundLastError = 0;
    for (int i = 0; i < entryCount; i++) {
        if (strcasecmp(entries[i].level, "ERROR") == 0) {
            lastError = entries[i];
            foundLastError = 1;
        }
    }

    if (foundLastError) {
        printf("Last ERROR log:\n");
        printf("  Timestamp: %s\n", lastError.timestamp);
        printf("  Message: %s\n", lastError.message);
    } else {
        printf("No ERROR logs found.\n");
    }

    // Summarizing unique message types
    printf("\nUnique Messages Count:\n");
    int messageCount[100] = {0}; // To track counts of unique messages
    char messages[100][MAX_LOG_SIZE]; // To store unique messages
    int uniqueCount = 0;

    for (int i = 0; i < entryCount; i++) {
        int found = 0;
        for (int j = 0; j < uniqueCount; j++) {
            if (strcmp(entries[i].message, messages[j]) == 0) {
                messageCount[j]++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(messages[uniqueCount], entries[i].message);
            messageCount[uniqueCount] = 1;
            uniqueCount++;
        }
    }

    for (int i = 0; i < uniqueCount; i++) {
        printf("Message: \"%s\" | Count: %d\n", messages[i], messageCount[i]);
    }

    printf("End of Log Analysis Report.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    analyzeLogs(argv[1]);
    return EXIT_SUCCESS;
}