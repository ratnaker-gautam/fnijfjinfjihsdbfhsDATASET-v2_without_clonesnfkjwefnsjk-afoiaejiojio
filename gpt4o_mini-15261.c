//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1024
#define MAX_ERRORS 100

typedef struct {
    char errorType[50];
    int count;
} ErrorCount;

void addErrorCount(ErrorCount* errorCounts, int* errorCount, const char* errorType) {
    for (int i = 0; i < *errorCount; i++) {
        if (strcmp(errorCounts[i].errorType, errorType) == 0) {
            errorCounts[i].count++;
            return;
        }
    }

    // If errorType not found, add it as new
    strcpy(errorCounts[*errorCount].errorType, errorType);
    errorCounts[*errorCount].count = 1;
    (*errorCount)++;
}

void printSummary(ErrorCount* errorCounts, int errorCount) {
    printf("\nError Summary Report:\n");
    printf("----------------------\n");
    for (int i = 0; i < errorCount; i++) {
        printf("%s: %d occurrences\n", errorCounts[i].errorType, errorCounts[i].count);
    }
    printf("----------------------\n");
}

void analyzeLogFile(const char* fileName) {
    FILE* logFile = fopen(fileName, "r");
    if (!logFile) {
        perror("Error opening log file");
        return;
    }

    char logLine[MAX_LOG_SIZE];
    ErrorCount errorCounts[MAX_ERRORS];
    int errorCount = 0;

    while (fgets(logLine, sizeof(logLine), logFile)) {
        if (strstr(logLine, "ERROR")) {
            char* errorType = strtok(logLine, ":"); // Assuming format "ERROR: <type>"
            if (errorType) {
                // Just capture the error type after "ERROR "
                errorType += 6; // Skip "ERROR "
                addErrorCount(errorCounts, &errorCount, errorType);
            }
        }
    }

    fclose(logFile);
    printSummary(errorCounts, errorCount);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    analyzeLogFile(argv[1]);
    
    return EXIT_SUCCESS;
}