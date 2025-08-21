//Falcon-180B DATASET v1.0 Category: System event logger ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int entryCount;
    pthread_mutex_t mutex;
} Log;

void log_init(Log* log) {
    log->entryCount = 0;
    pthread_mutex_init(&log->mutex, NULL);
}

void log_add_entry(Log* log, const char* message) {
    pthread_mutex_lock(&log->mutex);

    if (log->entryCount >= MAX_LOG_ENTRIES) {
        pthread_mutex_unlock(&log->mutex);
        return;
    }

    strncpy(log->entries[log->entryCount].message, message, MAX_LOG_ENTRY_LENGTH);
    log->entries[log->entryCount].timestamp = time(NULL);
    log->entryCount++;

    pthread_mutex_unlock(&log->mutex);
}

void log_print_entries(Log* log) {
    pthread_mutex_lock(&log->mutex);

    for (int i = 0; i < log->entryCount; i++) {
        printf("%s (%ld)\n", log->entries[i].message, log->entries[i].timestamp);
    }

    pthread_mutex_unlock(&log->mutex);
}

int main() {
    Log log;
    log_init(&log);

    for (int i = 0; i < 10; i++) {
        sprintf(log.entries[i].message, "Log entry %d", i);
        log_add_entry(&log, log.entries[i].message);
    }

    log_print_entries(&log);

    return 0;
}