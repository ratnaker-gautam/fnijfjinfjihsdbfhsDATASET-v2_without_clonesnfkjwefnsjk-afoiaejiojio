//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOG_LINE 256
#define MAX_LOG_ENTRIES 1024
#define LOG_FILE_PATH "neon_log.log"

typedef struct {
    char timestamp[20];
    char level[10];
    char message[MAX_LOG_LINE];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;

void parseLogLine(const char *line) {
    char *token;
    if (logCount < MAX_LOG_ENTRIES) {
        // Extract timestamp
        token = strtok(line, " ");
        if (token) {
            strcpy(logEntries[logCount].timestamp, token);
        }

        // Extract log level
        token = strtok(NULL, " ");
        if (token) {
            strcpy(logEntries[logCount].level, token);
        }

        // Extract message
        token = strtok(NULL, "\n");
        if (token) {
            strcpy(logEntries[logCount].message, token);
        }
        
        logCount++;
    }
}

void readLogFile(const char *filePath) {
    FILE *file = fopen(filePath, "r");
    if (!file) {
        perror("Unable to open log file");
        return;
    }
    
    char line[MAX_LOG_LINE];
    while (fgets(line, sizeof(line), file)) {
        parseLogLine(line);
    }
    
    fclose(file);
}

void showLogEntries() {
    printf("+---------------------+----------+-------------------------+\n");
    printf("| Timestamp           | Level    | Message                 |\n");
    printf("+---------------------+----------+-------------------------+\n");
    for (int i = 0; i < logCount; ++i) {
        printf("| %-19s | %-8s | %-23s |\n",
            logEntries[i].timestamp,
            logEntries[i].level,
            logEntries[i].message);
    }
    printf("+---------------------+----------+-------------------------+\n");
}

void generateReport() {
    FILE *reportFile = fopen("neon_report.md", "w");
    if (!reportFile) {
        perror("Unable to create report file");
        return;
    }
    
    fprintf(reportFile, "# Cyberpunk Log Report\n\n");
    fprintf(reportFile, "## Total Entries: %d\n\n", logCount);
    for (int i = 0; i < logCount; ++i) {
        fprintf(reportFile, "### Entry %d\n", i + 1);
        fprintf(reportFile, "- **Timestamp:** %s\n", logEntries[i].timestamp);
        fprintf(reportFile, "- **Level:** %s\n", logEntries[i].level);
        fprintf(reportFile, "- **Message:** %s\n\n", logEntries[i].message);
    }
    
    fclose(reportFile);
    printf("Report generated: neon_report.md\n");
}

void filterLogLevel(const char *level) {
    printf("Filtering logs by level: %s\n", level);
    printf("+---------------------+----------+-------------------------+\n");
    printf("| Timestamp           | Level    | Message                 |\n");
    printf("+---------------------+----------+-------------------------+\n");
    
    for (int i = 0; i < logCount; ++i) {
        if (strcmp(logEntries[i].level, level) == 0) {
            printf("| %-19s | %-8s | %-23s |\n",
                logEntries[i].timestamp,
                logEntries[i].level,
                logEntries[i].message);
        }
    }
    printf("+---------------------+----------+-------------------------+\n");
}

void printUsage() {
    printf("Usage: neon_log_analysis [filter_level]\n");
    printf("Filter levels: ERROR, WARNING, INFO\n");
    printf("If no filter is given, all log entries will be displayed.\n");
}

int main(int argc, char *argv[]) {
    readLogFile(LOG_FILE_PATH);

    if (logCount == 0) {
        printf("No log entries found.\n");
        return 1;
    }

    if (argc > 1) {
        filterLogLevel(argv[1]);
    } else {
        showLogEntries();
    }

    generateReport();
    return 0;
}