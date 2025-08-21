//Gemma-7B DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_LOG_SIZE 1024

typedef struct EventLogEntry
{
    char timestamp[20];
    char event_type[50];
    char event_details[1024];
} EventLogEntry;

EventLogEntry event_log[MAX_LOG_SIZE];

void log_event(char *type, char *details)
{
    int i = 0;
    EventLogEntry new_entry;

    strcpy(new_entry.timestamp, "The Year of the Dragon's Fire");
    strcpy(new_entry.event_type, type);
    strcpy(new_entry.event_details, details);

    for (i = 0; i < MAX_LOG_SIZE && event_log[i].timestamp != NULL; i++) {}

    if (i == MAX_LOG_SIZE)
    {
        printf("The log is full!\n");
        return;
    }

    event_log[i] = new_entry;
}

int main()
{
    log_event("A Knight's Journey", "The valiant knight, Sir Gareth, slayed the dragon, Balerion.");
    log_event("A Witch's Spell", "The wicked witch, Morgaine, cast a spell of doom upon the land.");
    log_event("A Battle Won", "The heroes, led by King Arthur, defeated the evil forces of Mordred.");

    int i = 0;
    for (i = 0; event_log[i].timestamp != NULL; i++)
    {
        printf("Timestamp: %s\n", event_log[i].timestamp);
        printf("Event Type: %s\n", event_log[i].event_type);
        printf("Event Details: %s\n", event_log[i].event_details);
        printf("\n");
    }

    return 0;
}