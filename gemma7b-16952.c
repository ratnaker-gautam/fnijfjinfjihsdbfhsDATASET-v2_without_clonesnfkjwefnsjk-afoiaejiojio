//Gemma-7B DATASET v1.0 Category: System event logger ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1024

typedef struct EventLog
{
    char *events;
    int size;
    int head;
    int tail;
} EventLog;

void initializeEventLog(EventLog *log)
{
    log->events = malloc(MAX_LOG_SIZE);
    log->size = MAX_LOG_SIZE;
    log->head = 0;
    log->tail = -1;
}

void logEvent(EventLog *log, char *event)
{
    if ((log->tail + 1) % log->size == log->head)
    {
        // Circular buffer overflow, need to expand log
        expandEventLog(log);
    }

    log->events[log->tail] = event;
    log->tail = (log->tail + 1) % log->size;
}

void expandEventLog(EventLog *log)
{
    int newSize = log->size * 2;
    char *newEvents = malloc(newSize);

    for (int i = 0; i < log->size; i++)
    {
        newEvents[i] = log->events[i];
    }

    free(log->events);
    log->events = newEvents;
    log->size = newSize;
}

int main()
{
    EventLog log;
    initializeEventLog(&log);

    logEvent(&log, "User logged in");
    logEvent(&log, "User bought a book");
    logEvent(&log, "User read a book");

    for (int i = 0; i < log.size; i++)
    {
        printf("%s\n", log.events[i]);
    }

    return 0;
}