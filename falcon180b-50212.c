//Falcon-180B DATASET v1.0 Category: System event logger ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>

#define MAX_LOG_SIZE 1000000 // Maximum size of the log file in bytes
#define MAX_LOG_ENTRIES 1000 // Maximum number of log entries

typedef struct {
    char *message;
    time_t timestamp;
} LogEntry;

static FILE *logFile = NULL;
static int logFileSize = 0;
static int numLogEntries = 0;

void log_init() {
    logFile = fopen("event.log", "w");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
    logFileSize = 0;
    numLogEntries = 0;
}

void log_write(const char *format,...) {
    va_list args;
    va_start(args, format);
    char buffer[1024]; // Buffer to hold formatted message
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);

    if (logFileSize >= MAX_LOG_SIZE) {
        printf("Warning: Log file has reached maximum size. Oldest entries will be overwritten.\n");
    }

    fwrite(buffer, strlen(buffer), 1, logFile);
    logFileSize += strlen(buffer);

    if (numLogEntries >= MAX_LOG_ENTRIES) {
        fclose(logFile);
        logFile = fopen("event.log", "w");
        logFileSize = 0;
        numLogEntries = 0;
    }

    numLogEntries++;
}

void log_close() {
    fclose(logFile);
}

int main() {
    log_init();

    log_write("Starting program...\n");

    int i = 0;
    while (i < 10) {
        log_write("Iteration %d\n", i);
        i++;
        sleep(1);
    }

    log_write("Exiting program...\n");
    log_close();

    return 0;
}