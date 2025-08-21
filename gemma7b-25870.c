//Gemma-7B DATASET v1.0 Category: Log analysis ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_MAX_SIZE 1024
#define LOG_ENTRY_SIZE 256

typedef struct LogEntry
{
    char timestamp[LOG_ENTRY_SIZE];
    char message[LOG_ENTRY_SIZE];
} LogEntry;

typedef struct Log
{
    LogEntry **entries;
    int size;
    int capacity;
} Log;

Log *log_init(int capacity)
{
    Log *log = malloc(sizeof(Log));
    log->entries = NULL;
    log->size = 0;
    log->capacity = capacity;

    return log;
}

void log_add(Log *log, char *timestamp, char *message)
{
    LogEntry *new_entry = malloc(sizeof(LogEntry));

    strcpy(new_entry->timestamp, timestamp);
    strcpy(new_entry->message, message);

    if (log->size == log->capacity)
    {
        log_flush(log);
    }

    log->entries = realloc(log->entries, (log->size + 1) * sizeof(LogEntry));
    log->entries[log->size++] = new_entry;
}

void log_flush(Log *log)
{
    free(log->entries);
    log->entries = NULL;
    log->size = 0;
}

int main()
{
    Log *my_log = log_init(10);

    log_add(my_log, "2023-04-01 12:00:00", "This is the first log entry.");
    log_add(my_log, "2023-04-01 12:00:05", "This is the second log entry.");
    log_add(my_log, "2023-04-01 12:00:10", "This is the third log entry.");

    log_flush(my_log);

    return 0;
}