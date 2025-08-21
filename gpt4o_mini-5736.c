//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "system.log"
#define BUFFER_SIZE 256
#define TIME_STRING_SIZE 20

typedef struct LogEntry {
    char timestamp[TIME_STRING_SIZE];
    char logLevel[10];
    char message[BUFFER_SIZE];
} LogEntry;

// Function to get the current timestamp
void getCurrentTimestamp(char *buffer) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, TIME_STRING_SIZE, "%Y-%m-%d %H:%M:%S", tm_info);
}

// Function to log a message with a specified log level
void logMessage(const char *logLevel, const char *message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }
    
    char timestamp[TIME_STRING_SIZE];
    getCurrentTimestamp(timestamp);
    
    fprintf(file, "%s [%s]: %s\n", timestamp, logLevel, message);
    fclose(file);
}

// Function to read and analyze the log file
void analyzeLogs() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }
    
    char line[BUFFER_SIZE];
    int infoCount = 0;
    int warnCount = 0;
    int errorCount = 0;

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "INFO")) {
            infoCount++;
        } else if (strstr(line, "WARNING")) {
            warnCount++;
        } else if (strstr(line, "ERROR")) {
            errorCount++;
        }
    }
    
    fclose(file);
    
    printf("Log Analysis:\n");
    printf("INFO: %d\n", infoCount);
    printf("WARNING: %d\n", warnCount);
    printf("ERROR: %d\n", errorCount);
}

// Main function to demonstrate logging and analysis
int main() {
    logMessage("INFO", "Program started.");
    
    logMessage("INFO", "Performing initial checks.");
    
    // Simulating a warning condition
    logMessage("WARNING", "Low disk space on device.");
    
    // Simulating an error condition
    logMessage("ERROR", "Unable to open the configuration file.");
    
    logMessage("INFO", "All checks completed.");
    
    // Analyze the logs at the end of the program
    analyzeLogs();
    
    logMessage("INFO", "Program finished.");
    
    return 0;
}