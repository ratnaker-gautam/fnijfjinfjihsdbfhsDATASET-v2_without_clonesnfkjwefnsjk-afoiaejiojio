//Falcon-180B DATASET v1.0 Category: System event logger ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1000 // Maximum number of logs to store
#define LOG_FILE "event.log" // Name of the log file

typedef struct {
    time_t timestamp; // Timestamp of the event
    char message[256]; // Message describing the event
} LogEntry;

FILE* logFile; // Pointer to the log file
int logCount = 0; // Number of logs written

// Function to initialize the log file
void initLog() {
    logFile = fopen(LOG_FILE, "w");
    if (logFile == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }
}

// Function to close the log file
void closeLog() {
    fclose(logFile);
}

// Function to write a log entry
void writeLog(const char* message) {
    if (logCount >= MAX_LOG_SIZE) {
        printf("Warning: Log limit reached.\n");
        return;
    }

    LogEntry entry;
    entry.timestamp = time(NULL);
    strncpy(entry.message, message, sizeof(entry.message));

    fprintf(logFile, "%s\n", ctime(&entry.timestamp));
    fprintf(logFile, "%s\n", entry.message);

    logCount++;
}

// Main function
int main() {
    initLog();

    // Example usage
    writeLog("Program started");
    sleep(1);
    writeLog("Initialization complete");
    sleep(2);
    writeLog("Data processing in progress");
    sleep(3);
    writeLog("Data processing complete");

    closeLog();

    return 0;
}