//Falcon-180B DATASET v1.0 Category: System event logger ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_SIZE 1024

typedef struct {
    char message[MAX_LOG_ENTRY_SIZE];
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int numEntries = 0;

void logEvent(const char* message) {
    time_t now = time(NULL);
    struct tm* currentTime = localtime(&now);

    if (numEntries >= MAX_LOG_ENTRIES) {
        numEntries = 0;
    }

    strftime(log[numEntries].message, MAX_LOG_ENTRY_SIZE, "%Y-%m-%d %H:%M:%S", currentTime);
    strcat(log[numEntries].message, " ");
    strcat(log[numEntries].message, message);

    log[numEntries].timestamp = now;
    numEntries++;
}

void printLog() {
    printf("Log:\n");
    for (int i = 0; i < numEntries; i++) {
        printf("%s\n", log[i].message);
    }
}

int main() {
    logEvent("Program started");

    // Example events
    logEvent("Button clicked");
    logEvent("File saved");
    logEvent("Network request sent");

    printLog();

    return 0;
}