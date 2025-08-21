//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define LOG_FILE "application.log"

// Function to analyze the log file
void analyzeLogFile(const char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int infoCount = 0;
    int warnCount = 0;
    int errorCount = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }

    // Read the log file line by line
    while (fgets(line, sizeof(line), file)) {
        // Check for log level in the line
        if (strstr(line, "INFO") != NULL) {
            infoCount++;
        } else if (strstr(line, "WARN") != NULL) {
            warnCount++;
        } else if (strstr(line, "ERROR") != NULL) {
            errorCount++;
        }
    }

    fclose(file);

    // Print the analysis results
    printf("Log Analysis Results:\n");
    printf("INFO Count: %d\n", infoCount);
    printf("WARN Count: %d\n", warnCount);
    printf("ERROR Count: %d\n", errorCount);
}

int main() {
    printf("Welcome to the Log Analysis Tool!\n");
    printf("Analyzing log file: %s\n", LOG_FILE);
    
    analyzeLogFile(LOG_FILE);

    printf("Analysis complete. Thank you!\n");
    return 0;
}