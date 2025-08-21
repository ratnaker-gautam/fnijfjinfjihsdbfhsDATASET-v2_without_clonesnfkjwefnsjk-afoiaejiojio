//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define LOG_FILE "/var/log/my_program.log"

typedef struct {
    char message[1024];
    time_t timestamp;
} LogEntry;

static LogEntry logEntries[MAX_LOG_ENTRIES];
static int numLogEntries = 0;

void logMessage(const char* message) {
    if (numLogEntries >= MAX_LOG_ENTRIES) {
        return;
    }

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(logEntries[numLogEntries].message, sizeof(logEntries[numLogEntries].message), "%Y-%m-%d %H:%M:%S", tm);
    strcat(logEntries[numLogEntries].message, ": ");
    strcat(logEntries[numLogEntries].message, message);

    logEntries[numLogEntries].timestamp = now;
    numLogEntries++;
}

void writeLogToFile() {
    FILE* logFile = fopen(LOG_FILE, "w");
    if (logFile == NULL) {
        printf("Error: Could not open log file %s\n", LOG_FILE);
        return;
    }

    for (int i = 0; i < numLogEntries; i++) {
        fprintf(logFile, "%s\n", logEntries[i].message);
    }

    fclose(logFile);
}

int main() {
    logMessage("Program started");

    // Do some work here...

    logMessage("Program finished");

    writeLogToFile();

    return 0;
}