//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_LEVELS 3

typedef struct {
    char level[10];
    int count;
} LogLevelCount;

// Function to initialize log levels
void initializeLogLevels(LogLevelCount logLevels[]) {
    strcpy(logLevels[0].level, "INFO");
    logLevels[0].count = 0;

    strcpy(logLevels[1].level, "WARNING");
    logLevels[1].count = 0;

    strcpy(logLevels[2].level, "ERROR");
    logLevels[2].count = 0;
}

// Function to print the log summary
void printLogSummary(LogLevelCount logLevels[], int size) {
    printf("\nLog Summary:\n");
    printf("Level       Count\n");
    printf("------------- -----\n");
    for (int i = 0; i < size; i++) {
        printf("%-12s %d\n", logLevels[i].level, logLevels[i].count);
    }
}

int main() {
    FILE *logFile;
    LogLevelCount logLevels[MAX_LOG_LEVELS];
    char line[MAX_LINE_LENGTH];

    // Initialize the log level counts
    initializeLogLevels(logLevels);

    // Open the log file
    logFile = fopen("app.log", "r");
    if (logFile == NULL) {
        fprintf(stderr, "Could not open log file\n");
        return 1;
    }

    // Read each line from the log file and update counts
    while (fgets(line, sizeof(line), logFile)) {
        if (strstr(line, "INFO") != NULL) {
            logLevels[0].count++;
        } else if (strstr(line, "WARNING") != NULL) {
            logLevels[1].count++;
        } else if (strstr(line, "ERROR") != NULL) {
            logLevels[2].count++;
        }
    }

    // Close the log file
    fclose(logFile);

    // Print the log summary
    printLogSummary(logLevels, MAX_LOG_LEVELS);

    return 0;
}