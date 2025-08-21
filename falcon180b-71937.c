//Falcon-180B DATASET v1.0 Category: System event logger ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 256

// Struct to hold log entries
typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

// Global log array
LogEntry log[MAX_LOG_ENTRIES];

// Current log index
int logIndex = 0;

// Function to initialize the log
void initLog() {
    memset(log, 0, sizeof(log));
    logIndex = 0;
}

// Function to log a message
void logMessage(char* message) {
    if (logIndex >= MAX_LOG_ENTRIES) {
        printf("Log is full, cannot log message.\n");
        return;
    }

    strncpy(log[logIndex].message, message, MAX_LOG_ENTRY_LENGTH);
    log[logIndex].timestamp = time(NULL);

    logIndex++;

    printf("Logged message: %s\n", message);
}

// Function to print the log
void printLog() {
    if (logIndex == 0) {
        printf("Log is empty.\n");
        return;
    }

    for (int i = 0; i < logIndex; i++) {
        printf("%s - %s\n", ctime(&log[i].timestamp), log[i].message);
    }
}

int main() {
    initLog();

    logMessage("Program started.");

    // Simulate some program activity
    for (int i = 0; i < 10; i++) {
        char message[32];
        sprintf(message, "Activity %d", i);
        logMessage(message);
        sleep(1);
    }

    printLog();

    return 0;
}