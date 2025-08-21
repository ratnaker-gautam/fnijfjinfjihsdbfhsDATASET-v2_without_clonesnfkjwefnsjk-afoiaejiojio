//Gemma-7B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_SIZE 1024

typedef struct EventLog
{
    char *data;
    int size;
    int capacity;
    int head;
    int tail;
} EventLog;

EventLog *log_init(int capacity)
{
    EventLog *log = malloc(sizeof(EventLog));

    log->data = malloc(capacity * LOG_SIZE);
    log->size = 0;
    log->capacity = capacity;
    log->head = 0;
    log->tail = -1;

    return log;
}

void log_add(EventLog *log, char *message)
{
    int len = strlen(message) + 1;

    if (log->size + len >= log->capacity)
    {
        log_flush(log);
    }

    log->data[++log->tail] = malloc(len);
    strcpy(log->data[log->tail], message);
    log->size++;
}

void log_flush(EventLog *log)
{
    free(log->data[log->head]);
    log->size--;
    log->head++;
    log->tail = log->head - 1;
}

int main()
{
    EventLog *log = log_init(10);

    log_add(log, "This is an event log message.");
    log_add(log, "Another event log message.");
    log_add(log, "The log is full!");

    log_flush(log);

    log_add(log, "This message should be added to the log, after the flush.");

    for (int i = 0; i < log->size; i++)
    {
        printf("%s\n", log->data[i]);
    }

    return 0;
}