//Falcon-180B DATASET v1.0 Category: System event logger ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000 // Maximum number of logs to store
#define MAX_LOG_LENGTH 256 // Maximum length of each log message

// Log structure
typedef struct {
    char message[MAX_LOG_LENGTH]; // Log message
    time_t timestamp; // Timestamp of the log message
} Log;

// Function prototypes
void initLogger(void);
void logMessage(char* message);
void printLogs(void);

// Global variables
Log logs[MAX_LOG_SIZE]; // Array to store logs
int logCount = 0; // Number of logs stored

int main() {
    initLogger();

    logMessage("Program started");

    // Example code to generate logs
    for (int i = 0; i < 10; i++) {
        sprintf(logs[logCount].message, "Log message %d", i);
        logs[logCount].timestamp = time(NULL);
        logCount++;
    }

    printLogs();

    return 0;
}

// Initializes the logger
void initLogger() {
    memset(logs, 0, sizeof(logs));
    logCount = 0;
}

// Logs a message with a timestamp
void logMessage(char* message) {
    if (logCount >= MAX_LOG_SIZE) {
        return;
    }

    strncpy(logs[logCount].message, message, MAX_LOG_LENGTH - 1);
    logs[logCount].message[MAX_LOG_LENGTH - 1] = '\0'; // Ensure null termination
    logs[logCount].timestamp = time(NULL);
    logCount++;
}

// Prints all logs in reverse chronological order
void printLogs() {
    for (int i = logCount - 1; i >= 0; i--) {
        printf("%s (%ld)\n", logs[i].message, logs[i].timestamp);
    }
}