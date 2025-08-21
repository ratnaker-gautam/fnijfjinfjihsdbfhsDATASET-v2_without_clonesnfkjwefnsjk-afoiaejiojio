//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_SIZE 512

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_SIZE];
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int numLogEntries = 0;

void logMessage(char* message) {
    time_t now = time(NULL);
    struct tm* currentTime = localtime(&now);
    char timestamp[32];
    strftime(timestamp, 32, "%Y-%m-%d %H:%M:%S", currentTime);

    strncpy(log[numLogEntries].message, message, MAX_LOG_ENTRY_SIZE - 1);
    log[numLogEntries].message[MAX_LOG_ENTRY_SIZE - 1] = '\0';
    log[numLogEntries].timestamp = now;

    numLogEntries++;

    if (numLogEntries >= MAX_LOG_ENTRIES) {
        numLogEntries = 0;
    }
}

void printLog() {
    time_t now = time(NULL);
    struct tm* currentTime = localtime(&now);
    char currentTimestamp[32];
    strftime(currentTimestamp, 32, "%Y-%m-%d %H:%M:%S", currentTime);

    printf("Log for %s:\n", currentTimestamp);

    for (int i = 0; i < numLogEntries; i++) {
        printf("%s - %s\n", ctime(&log[i].timestamp), log[i].message);
    }
}

int main() {
    logMessage("Program started");

    // Example usage
    printf("Hello, World!\n");
    logMessage("Hello, World!");

    sleep(1);

    logMessage("Program ended");

    printLog();

    return 0;
}