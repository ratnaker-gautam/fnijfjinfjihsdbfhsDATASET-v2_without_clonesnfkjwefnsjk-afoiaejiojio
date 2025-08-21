//Gemma-7B DATASET v1.0 Category: System event logger ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LOG_ENTRIES 1024

typedef struct LogEntry {
    char timestamp[26];
    char event_name[256];
    char event_data[2048];
} LogEntry;

LogEntry log_entries[MAX_LOG_ENTRIES] = {0};

int next_log_entry = 0;

void log_event(char *event_name, char *event_data)
{
    if (next_log_entry >= MAX_LOG_ENTRIES) {
        printf("Log full!\n");
        return;
    }

    LogEntry *new_entry = &log_entries[next_log_entry];

    time_t t = time(NULL);
    strftime(new_entry->timestamp, sizeof(new_entry->timestamp), "%H:%M:%S", localtime(&t));

    strcpy(new_entry->event_name, event_name);
    strcpy(new_entry->event_data, event_data);

    next_log_entry++;
}

int main()
{
    log_event("System boot", "System booted successfully.");
    log_event("User login", "User named John Doe logged in.");
    log_event("File created", "New file named myfile.txt was created.");

    for (int i = 0; i < next_log_entry; i++) {
        LogEntry *entry = &log_entries[i];
        printf("Timestamp: %s\n", entry->timestamp);
        printf("Event name: %s\n", entry->event_name);
        printf("Event data: %s\n", entry->event_data);
        printf("\n");
    }

    return 0;
}