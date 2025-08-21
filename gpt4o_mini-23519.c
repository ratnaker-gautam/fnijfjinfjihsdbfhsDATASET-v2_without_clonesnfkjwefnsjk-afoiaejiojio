//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_TYPES 3

enum LogLevel { INFO, WARNING, ERROR, UNKNOWN };

// Function prototypes
enum LogLevel getLogLevel(const char *line);
void analyzeLogs(const char *filename);
void printSummary(int counts[]);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("✨ Welcome to the Ultimate Log Analyzer! ✨\n");
        printf("Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("🔍 Analyzing log file: %s ...\n", argv[1]);
    analyzeLogs(argv[1]);

    return EXIT_SUCCESS;
}

enum LogLevel getLogLevel(const char *line) {
    if (strstr(line, "INFO") != NULL) {
        return INFO;
    } else if (strstr(line, "WARNING") != NULL) {
        return WARNING;
    } else if (strstr(line, "ERROR") != NULL) {
        return ERROR;
    }
    return UNKNOWN;
}

void analyzeLogs(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int counts[MAX_LOG_TYPES] = {0}; // To count INFO, WARNING, ERROR
    while (fgets(line, sizeof(line), file)) {
        enum LogLevel level = getLogLevel(line);
        if (level != UNKNOWN) {
            counts[level]++;
        }
    }

    fclose(file);
    printSummary(counts);
}

void printSummary(int counts[]) {
    printf("📊 Log Analysis Summary:\n");
    printf("INFO   : %d occurrences\n", counts[INFO]);
    printf("WARNING: %d occurrences\n", counts[WARNING]);
    printf("ERROR  : %d occurrences\n", counts[ERROR]);
    printf("🎉 Analysis complete! Clear your log files ... or not, you might need them! 🎉\n");
}