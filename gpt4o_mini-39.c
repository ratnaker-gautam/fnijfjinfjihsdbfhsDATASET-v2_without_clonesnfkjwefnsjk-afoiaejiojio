//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_DESCRIPTION_LENGTH 256

typedef struct {
    char timestamp[30];
    char description[MAX_DESCRIPTION_LENGTH];
} Event;

void log_event(Event *events, int *event_count, const char *description) {
    if (*event_count >= MAX_EVENTS) {
        printf("Darling, the journal is full! Time to immortalize these moments in your heart.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(events[*event_count].timestamp, sizeof(events[*event_count].timestamp), "%Y-%m-%d %H:%M:%S", t);
    strncpy(events[*event_count].description, description, MAX_DESCRIPTION_LENGTH);
    (*event_count)++;
    
    printf("A beautiful moment recorded: \"%s\" at %s.\n", description, events[*event_count - 1].timestamp);
}

void display_events(Event *events, int event_count) {
    printf("\n--- Chronicle of My Heart ---\n");
    
    for (int i = 0; i < event_count; i++) {
        printf("%s: %s\n", events[i].timestamp, events[i].description);
    }
    
    printf("\n--- End of Chronicle ---\n");
}

int main() {
    Event events[MAX_EVENTS];
    int event_count = 0;
    char description[MAX_DESCRIPTION_LENGTH];
    
    printf("Welcome, dear poet, to the Chronology of Love!\n");
    
    while (1) {
        printf("Gaze into your heart and express a moment of inspiration (or type 'exit' to leave): ");
        fgets(description, sizeof(description), stdin);
        description[strcspn(description, "\n")] = 0; // Remove trailing newline
        
        if (strcmp(description, "exit") == 0) {
            printf("Farewell, sweet soul. May your heart forever sing!\n");
            break;
        }
        
        log_event(events, &event_count, description);
    }
    
    display_events(events, event_count);
    
    return 0;
}