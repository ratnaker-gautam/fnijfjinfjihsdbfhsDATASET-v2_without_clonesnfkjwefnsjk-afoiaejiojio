//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000
#define SUSPICIOUS_KEYWORD "unauthorized"

// Structure to hold log entries
typedef struct {
    char timestamp[20];
    char message[MAX_LINE_LENGTH];
} LogEntry;

// Function to detect suspicious entries in the logs
void detectSuspiciousEntries(LogEntry logs[], int logCount) {
    printf("\n--- Intrusion Detection Report ---\n");

    for (int i = 0; i < logCount; i++) {
        if (strstr(logs[i].message, SUSPICIOUS_KEYWORD) != NULL) {
            printf("Suspicious Entry Found:\n");
            printf("Timestamp: %s\n", logs[i].timestamp);
            printf("Message: %s\n\n", logs[i].message);
        }
    }
}

// Function to load logs from a file
int loadLogs(const char *filename, LogEntry logs[]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        return -1;
    }

    int logCount = 0;
    while (fscanf(file, "%19s %[^\n]", logs[logCount].timestamp, logs[logCount].message) != EOF && logCount < MAX_LOG_ENTRIES) {
        logCount++;
    }

    fclose(file);
    return logCount;
}

// Main function to run the intrusion detection system
int main() {
    LogEntry logs[MAX_LOG_ENTRIES];
    
    printf("Welcome to the Peaceful Intrusion Detection System!\n");
    printf("We analyze your logs with love and care.\n");
    
    const char *logFile = "system_logs.txt";
    int logCount = loadLogs(logFile, logs);

    if (logCount < 0) {
        return EXIT_FAILURE;  // Error loading logs
    }
    
    printf("Successfully loaded %d log entries from %s\n", logCount, logFile);
    
    // Detect suspicious entries
    detectSuspiciousEntries(logs, logCount);
    
    printf("Thank you for allowing us to keep your system safe!\n");
    return EXIT_SUCCESS;
}