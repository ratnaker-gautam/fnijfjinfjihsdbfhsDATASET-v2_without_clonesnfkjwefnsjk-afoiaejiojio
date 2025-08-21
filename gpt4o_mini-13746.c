//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINES 1000
#define LOG_LINE_LENGTH 256

void displayUsage() {
    printf("Usage: log_analyzer <log_file_path>\n");
}

void analyzeLog(char *logFilePath) {
    FILE *file = fopen(logFilePath, "r");
    if (!file) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    char logLine[LOG_LINE_LENGTH];
    int errorCount = 0;
    int warningCount = 0;
    int infoCount = 0;

    // Store lines for detailed analysis later
    char *logLines[MAX_LOG_LINES];
    int lineCount = 0;

    while (fgets(logLine, LOG_LINE_LENGTH, file) && lineCount < MAX_LOG_LINES) {
        logLines[lineCount] = strdup(logLine);
        if (strstr(logLine, "ERROR")) {
            errorCount++;
        } else if (strstr(logLine, "WARNING")) {
            warningCount++;
        } else if (strstr(logLine, "INFO")) {
            infoCount++;
        }
        lineCount++;
    }

    fclose(file);

    // Display summary
    printf("Log Analysis Summary:\n");
    printf("Total lines analyzed: %d\n", lineCount);
    printf("ERROR logs: %d\n", errorCount);
    printf("WARNING logs: %d\n", warningCount);
    printf("INFO logs: %d\n", infoCount);

    // Detailed log analysis
    printf("\n--- Detailed Log Output ---\n");
    for (int i = 0; i < lineCount; i++) {
        printf("%s", logLines[i]);
        free(logLines[i]); // Freeing allocated memory
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayUsage();
        return EXIT_FAILURE;
    }

    analyzeLog(argv[1]);
    
    return EXIT_SUCCESS;
}