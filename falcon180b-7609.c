//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define LOG_ENTRY_SIZE 256

// Log entry structure
typedef struct {
    char message[LOG_ENTRY_SIZE];
    time_t timestamp;
} LogEntry;

// Log system structure
typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int currentEntry;
} LogSystem;

// Initialize the log system
void initLogSystem(LogSystem* log) {
    memset(log, 0, sizeof(LogSystem));
}

// Add a log entry
void addLogEntry(LogSystem* log, const char* message) {
    time_t now = time(NULL);
    strncpy(log->entries[log->currentEntry].message, message, LOG_ENTRY_SIZE - 1);
    log->entries[log->currentEntry].timestamp = now;
    log->currentEntry = (log->currentEntry + 1) % MAX_LOG_ENTRIES;
}

// Print the log entries
void printLog(const LogSystem* log) {
    for (int i = 0; i < MAX_LOG_ENTRIES; ++i) {
        if (log->entries[i].timestamp == 0) {
            break;
        }
        printf("%s (%ld)\n", log->entries[i].message, log->entries[i].timestamp);
    }
}

// Example usage
int main() {
    LogSystem log;
    initLogSystem(&log);

    addLogEntry(&log, "System started");
    addLogEntry(&log, "Event A occurred");
    addLogEntry(&log, "Event B occurred");

    printLog(&log);

    return 0;
}