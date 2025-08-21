//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_DESCRIPTION_LENGTH 256

typedef struct {
    char description[EVENT_DESCRIPTION_LENGTH];
    time_t timestamp;
} Event;

void log_event(Event events[], int *event_count, const char *description) {
    if (*event_count < MAX_EVENTS) {
        strncpy(events[*event_count].description, description, EVENT_DESCRIPTION_LENGTH);
        events[*event_count].timestamp = time(NULL);
        (*event_count)++;
        
        FILE *file = fopen("event_log.txt", "a");
        if (file == NULL) {
            fprintf(stderr, "Could not open log file for writing.\n");
            return;
        }
        
        fprintf(file, "%ld: %s\n", events[*event_count - 1].timestamp, events[*event_count - 1].description);
        fclose(file);
    } else {
        printf("Event log is full. Cannot log more events.\n");
    }
}

void display_events(Event events[], int event_count) {
    printf("Sherlock Holmes' Event Log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%ld: %s\n", events[i].timestamp, events[i].description);
    }
}

void search_event(Event events[], int event_count, const char *query) {
    printf("Searching for events containing: \"%s\"\n", query);
    int found = 0;
    for (int i = 0; i < event_count; i++) {
        if (strstr(events[i].description, query) != NULL) {
            printf("%ld: %s\n", events[i].timestamp, events[i].description);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No events found containing: \"%s\"\n", query);
    }
}

int main() {
    Event events[MAX_EVENTS];
    int event_count = 0;
    char command[EVENT_DESCRIPTION_LENGTH];
    
    printf("Welcome to Sherlock Holmes' Event Logger!\n");
    
    while (1) {
        printf("Enter an event to log (or type 'exit' to quit, 'display' to show logs, 'search' to find an event):\n");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        
        if (strcmp(command, "exit") == 0) {
            printf("Farewell! Until we meet again.\n");
            break;
        } else if (strcmp(command, "display") == 0) {
            display_events(events, event_count);
        } else if (strcmp(command, "search") == 0) {
            printf("Please enter the search term:\n");
            fgets(command, sizeof(command), stdin);
            command[strcspn(command, "\n")] = 0; // Remove newline character
            search_event(events, event_count, command);
        } else {
            log_event(events, &event_count, command);
            printf("Event logged: %s\n", command);
        }
    }

    return 0;
}