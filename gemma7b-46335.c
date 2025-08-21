//Gemma-7B DATASET v1.0 Category: System event logger ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LOG_SIZE 1024

typedef struct EventLog
{
    char *data;
    int size;
    int capacity;
} EventLog;

EventLog *createEventLog(int capacity)
{
    EventLog *log = malloc(sizeof(EventLog));
    log->data = malloc(capacity * MAX_LOG_SIZE);
    log->size = 0;
    log->capacity = capacity;

    return log;
}

void logEvent(EventLog *log, char *event, int severity)
{
    char timestamp[26] = "";
    time_t t = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&t));

    char message[MAX_LOG_SIZE] = "";
    snprintf(message, MAX_LOG_SIZE, "[%s] - %s - %s", timestamp, event, severity);

    if (log->size >= log->capacity)
    {
        log->size = 0;
        free(log->data);
        log->data = malloc(log->capacity * MAX_LOG_SIZE);
    }

    strcat(log->data, message);
    log->size++;
}

int main()
{
    EventLog *log = createEventLog(10);

    logEvent(log, "System boot", 0);
    logEvent(log, "User logged in", 1);
    logEvent(log, "File downloaded", 2);

    printf("Log:\n");
    printf("%s", log->data);

    free(log->data);
    free(log);

    return 0;
}