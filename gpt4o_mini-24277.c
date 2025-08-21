//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_ENTRIES 1000

typedef struct {
    char date[20];
    char time[10];
    char logLevel[10];
    char message[MAX_LINE_LENGTH];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_ENTRIES];
    int count;
} LogCollection;

// Function to parse a single line of the log
int parseLogLine(const char *line, LogEntry *entry) {
    return sscanf(line, "%19s %9s %9s %[^\n]", entry->date, entry->time, entry->logLevel, entry->message);
}

// Function to read logs from a file
int readLogs(const char *filename, LogCollection *logCollection) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    logCollection->count = 0;

    while (fgets(line, sizeof(line), file) && logCollection->count < MAX_ENTRIES) {
        LogEntry entry;
        if (parseLogLine(line, &entry) == 4) {
            logCollection->entries[logCollection->count++] = entry;
        }
    }

    fclose(file);
    return 0;
}

// Function to count occurrences of each log level
void countLogLevels(const LogCollection *logCollection) {
    int infoCount = 0, warningCount = 0, errorCount = 0;

    for (int i = 0; i < logCollection->count; i++) {
        if (strcmp(logCollection->entries[i].logLevel, "INFO") == 0) {
            infoCount++;
        } else if (strcmp(logCollection->entries[i].logLevel, "WARNING") == 0) {
            warningCount++;
        } else if (strcmp(logCollection->entries[i].logLevel, "ERROR") == 0) {
            errorCount++;
        }
    }

    printf("Log Level Counts:\n");
    printf("INFO: %d\n", infoCount);
    printf("WARNING: %d\n", warningCount);
    printf("ERROR: %d\n", errorCount);
}

// Function to find the most frequent log messages
void findFrequentMessages(const LogCollection *logCollection) {
    int frequency[MAX_ENTRIES] = {0};
    char messages[MAX_ENTRIES][MAX_LINE_LENGTH];
    int uniqueCount = 0;

    for (int i = 0; i < logCollection->count; i++) {
        int j;
        for(j = 0; j < uniqueCount; j++) {
            if (strcmp(logCollection->entries[i].message, messages[j]) == 0) {
                frequency[j]++;
                break;
            }
        }
        if (j == uniqueCount && uniqueCount < MAX_ENTRIES) {
            strcpy(messages[uniqueCount], logCollection->entries[i].message);
            frequency[uniqueCount] = 1;
            uniqueCount++;
        }
    }

    printf("\nMost Frequent Log Messages:\n");

    for (int i = 0; i < uniqueCount; i++) {
        printf("%s: %d\n", messages[i], frequency[i]);
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    LogCollection logCollection;

    if (readLogs(argv[1], &logCollection) != 0) {
        return EXIT_FAILURE;
    }

    printf("Total Log Entries: %d\n", logCollection.count);

    countLogLevels(&logCollection);
    findFrequentMessages(&logCollection);

    return EXIT_SUCCESS;
}