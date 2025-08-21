//Gemma-7B DATASET v1.0 Category: System event logger ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENT_SIZE 256

typedef struct EventLog
{
    char *events;
    int size;
    int capacity;
} EventLog;

EventLog *createEventLog(int capacity)
{
    EventLog *log = malloc(sizeof(EventLog));
    log->events = malloc(capacity * MAX_EVENT_SIZE);
    log->size = 0;
    log->capacity = capacity;
    return log;
}

void logEvent(EventLog *log, char *event)
{
    if (log->size == log->capacity)
    {
        expandEventLog(log);
    }
    strcpy(log->events[log->size++], event);
}

void expandEventLog(EventLog *log)
{
    log->events = realloc(log->events, log->capacity * MAX_EVENT_SIZE * 2);
    log->capacity *= 2;
}

int main()
{
    EventLog *log = createEventLog(10);
    logEvent(log, "User logged in");
    logEvent(log, "User purchased item");
    logEvent(log, "User updated profile");

    for (int i = 0; i < log->size; i++)
    {
        printf("%s\n", log->events[i]);
    }

    free(log->events);
    free(log);

    return 0;
}