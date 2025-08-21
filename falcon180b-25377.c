//Falcon-180B DATASET v1.0 Category: System event logger ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define LOG_ENTRY_SIZE 64

typedef struct {
    time_t timestamp;
    char message[LOG_ENTRY_SIZE];
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int logIndex = 0;

void logMessage(char* msg) {
    if (logIndex >= MAX_LOG_ENTRIES) {
        logIndex = 0;
    }

    time_t now = time(NULL);
    strncpy(log[logIndex].message, msg, LOG_ENTRY_SIZE);
    log[logIndex].timestamp = now;

    logIndex++;
}

void printLog() {
    printf("Log:\n");
    for (int i = 0; i < logIndex; i++) {
        printf("%s - %s\n", ctime(&log[i].timestamp), log[i].message);
    }
}

int main() {
    logMessage("Program started");

    // Example code that generates log messages
    for (int i = 0; i < 10; i++) {
        char msg[64];
        sprintf(msg, "Iteration %d", i);
        logMessage(msg);
        sleep(1);
    }

    logMessage("Program ended");

    printLog();

    return 0;
}