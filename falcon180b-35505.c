//Falcon-180B DATASET v1.0 Category: System event logger ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

// Struct to hold log entry data
typedef struct {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_SIZE];
} LogEntry;

// Global variables
FILE *logFile = NULL;
int numEntries = 0;

// Function prototypes
void initLogger();
void logMessage(const char *message);
void closeLogger();

// Initialize the logger
void initLogger() {
    time_t now = time(NULL);
    char logFileName[64];
    sprintf(logFileName, "event_log_%ld.txt", now);

    logFile = fopen(logFileName, "w");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    printf("Logger initialized.\n");
}

// Log a message to the file
void logMessage(const char *message) {
    if (numEntries >= MAX_LOG_ENTRIES) {
        printf("Warning: Log is full. Discarding message.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

    LogEntry entry = {
       .timestamp = now,
       .message = message
    };

    fprintf(logFile, "%s - %s\n", timestamp, entry.message);
    numEntries++;
}

// Close the logger and save the log file
void closeLogger() {
    fclose(logFile);

    printf("Logger closed.\n");
}

int main() {
    initLogger();

    // Example usage
    logMessage("Program started.");
    sleep(1);
    logMessage("Some event occurred.");
    sleep(2);
    logMessage("Program ended.");

    closeLogger();

    return 0;
}