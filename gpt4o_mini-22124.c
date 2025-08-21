//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char timestamp[20];
    char logLevel[10];
    char message[200];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} Log;

void parseLogLine(const char *line, LogEntry *entry) {
    sscanf(line, "%19s %9s %[^\n]", entry->timestamp, entry->logLevel, entry->message);
}

void loadLogFile(const char *filename, Log *log) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    log->count = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file) && log->count < MAX_LOG_ENTRIES) {
        parseLogLine(line, &log->entries[log->count]);
        log->count++;
    }

    fclose(file);
}

void printLog(Log *log) {
    for (int i = 0; i < log->count; i++) {
        printf("[%s] %s: %s\n", log->entries[i].timestamp, log->entries[i].logLevel, log->entries[i].message);
    }
}

void filterByLogLevel(Log *log, const char *level) {
    for (int i = 0; i < log->count; i++) {
        if (strcmp(log->entries[i].logLevel, level) == 0) {
            printf("[%s] %s: %s\n", log->entries[i].timestamp, log->entries[i].logLevel, log->entries[i].message);
        }
    }
}

void countLogLevels(Log *log) {
    int infoCount = 0, warningCount = 0, errorCount = 0;

    for (int i = 0; i < log->count; i++) {
        if (strcmp(log->entries[i].logLevel, "INFO") == 0) {
            infoCount++;
        } else if (strcmp(log->entries[i].logLevel, "WARNING") == 0) {
            warningCount++;
        } else if (strcmp(log->entries[i].logLevel, "ERROR") == 0) {
            errorCount++;
        }
    }

    printf("Log Level Counts:\n");
    printf("INFO: %d\n", infoCount);
    printf("WARNING: %d\n", warningCount);
    printf("ERROR: %d\n", errorCount);
}

void saveFilteredLogsToFile(Log *log, const char *level, const char *outputFilename) {
    FILE *file = fopen(outputFilename, "w");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s for writing\n", outputFilename);
        return;
    }

    for (int i = 0; i < log->count; i++) {
        if (strcmp(log->entries[i].logLevel, level) == 0) {
            fprintf(file, "[%s] %s: %s\n", log->entries[i].timestamp, log->entries[i].logLevel, log->entries[i].message);
        }
    }

    fclose(file);
    printf("Filtered logs saved to %s\n", outputFilename);
}

void displayHelp() {
    printf("Log Analysis Program Help:\n");
    printf("Usage: log_analysis <input_file> <filter_level> <output_file>\n");
    printf("Options:\n");
    printf("  input_file      Path to the log file to analyze\n");
    printf("  filter_level    Log level to filter by (INFO, WARNING, ERROR)\n");
    printf("  output_file     Path to save filtered logs (optional)\n");
}

int main(int argc, char *argv[]) {
    if (argc < 3 || argc > 4) {
        displayHelp();
        return EXIT_FAILURE;
    }

    Log log;
    loadLogFile(argv[1], &log);
    
    printf("All Logs:\n");
    printLog(&log);
    
    printf("\nFiltered Logs (%s):\n", argv[2]);
    filterByLogLevel(&log, argv[2]);

    countLogLevels(&log);

    if (argc == 4) {
        saveFilteredLogsToFile(&log, argv[2], argv[3]);
    }

    return EXIT_SUCCESS;
}