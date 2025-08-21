//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define LOG_TYPE_COUNT 3

// Enumeration for log types
typedef enum {
    ERROR,
    WARNING,
    INFO,
    LOG_TYPE_UNKNOWN
} LogType;

// Function to get log type based on the string
LogType getLogType(const char *logLine) {
    if (strstr(logLine, "ERROR") != NULL) {
        return ERROR;
    } else if (strstr(logLine, "WARNING") != NULL) {
        return WARNING;
    } else if (strstr(logLine, "INFO") != NULL) {
        return INFO;
    }
    return LOG_TYPE_UNKNOWN;
}

// Function to analyze the log file
void analyzeLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int logCounts[LOG_TYPE_COUNT] = {0};

    while (fgets(line, sizeof(line), file)) {
        LogType logType = getLogType(line);
        switch (logType) {
            case ERROR:
                logCounts[ERROR]++;
                break;
            case WARNING:
                logCounts[WARNING]++;
                break;
            case INFO:
                logCounts[INFO]++;
                break;
            case LOG_TYPE_UNKNOWN:
            default:
                break;
        }
    }
    
    fclose(file);

    // Print the log analysis report
    printf("Log Analysis Report for file: %s\n", filename);
    printf("------------------------------------------------\n");
    printf("ERROR Count   : %d\n", logCounts[ERROR]);
    printf("WARNING Count : %d\n", logCounts[WARNING]);
    printf("INFO Count    : %d\n", logCounts[INFO]);
    printf("------------------------------------------------\n");
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    analyzeLogFile(argv[1]);

    return EXIT_SUCCESS;
}