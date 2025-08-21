//Gemma-7B DATASET v1.0 Category: System event logger ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024

typedef struct LogEntry
{
    char timestamp[26];
    char event_type[50];
    char event_details[MAX_LOG_SIZE];
} LogEntry;

LogEntry log_entries[MAX_LOG_SIZE] = {0};

int log_index = 0;

void log_event(char *event_type, char *event_details)
{
    LogEntry new_entry;

    time_t t = time(NULL);
    strftime(new_entry.timestamp, sizeof(new_entry.timestamp), "%H:%M:%S", localtime(&t));

    strcpy(new_entry.event_type, event_type);
    strcpy(new_entry.event_details, event_details);

    log_entries[log_index++] = new_entry;

    if (log_index >= MAX_LOG_SIZE)
    {
        log_index = 0;
    }
}

int main()
{
    log_event("System Boot", "System started successfully.");
    log_event("User Login", "User John Doe logged in.");
    log_event("Application Launch", "Application XYZ launched.");

    for (int i = 0; i < log_index; i++)
    {
        printf("Timestamp: %s\n", log_entries[i].timestamp);
        printf("Event Type: %s\n", log_entries[i].event_type);
        printf("Event Details: %s\n", log_entries[i].event_details);
        printf("\n");
    }

    return 0;
}