//Gemma-7B DATASET v1.0 Category: System event logger ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1024

typedef struct LogEntry
{
    char timestamp[64];
    char event_name[64];
    char event_details[MAX_LOG_SIZE];
    struct LogEntry* next;
} LogEntry;

LogEntry* head = NULL;

void log_event(char* name, char* details)
{
    LogEntry* new_entry = (LogEntry*)malloc(sizeof(LogEntry));

    time_t t = time(NULL);
    strftime(new_entry->timestamp, sizeof(new_entry->timestamp), "%Y-%m-%d %H:%M:%S", localtime(&t));

    strcpy(new_entry->event_name, name);
    strcpy(new_entry->event_details, details);

    new_entry->next = NULL;

    if (head == NULL)
    {
        head = new_entry;
    }
    else
    {
        LogEntry* current = head;
        while (current->next)
        {
            current = current->next;
        }
        current->next = new_entry;
    }
}

int main()
{
    log_event("Math Function Call", "Logarithm function called with x = 5 and y = 2.");
    log_event("Array Manipulation", "Array elements rearranged in descending order.");
    log_event("Control Flow", "If statement executed with condition true.");

    LogEntry* current = head;
    while (current)
    {
        printf("Timestamp: %s\n", current->timestamp);
        printf("Event Name: %s\n", current->event_name);
        printf("Event Details: %s\n", current->event_details);
        printf("\n");
        current = current->next;
    }

    return 0;
}