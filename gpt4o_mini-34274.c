//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_LENGTH 256

typedef struct {
    char timestamp[20];
    char faction[50];
    char event[EVENT_LENGTH];
} Event;

Event eventLog[MAX_EVENTS];
int eventCount = 0;

// Function to get current timestamp
void getTimestamp(char *buffer) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", t);
}

// Function to log an event
void logEvent(const char *faction, const char *event) {
    if (eventCount < MAX_EVENTS) {
        getTimestamp(eventLog[eventCount].timestamp);
        strncpy(eventLog[eventCount].faction, faction, sizeof(eventLog[eventCount].faction) - 1);
        strncpy(eventLog[eventCount].event, event, EVENT_LENGTH - 1);
        eventCount++;
    } else {
        printf("Event log is full. Can't log more events.\n");
    }
}

// Function to display the event log
void displayLog() {
    printf("\n--- Event Log ---\n");
    for (int i = 0; i < eventCount; i++) {
        printf("[%s] [%s]: %s\n", eventLog[i].timestamp, eventLog[i].faction, eventLog[i].event);
    }
}

// Main function
int main() {
    char faction[50];
    char event[EVENT_LENGTH];
    char continueLogging;

    printf("Post-Apocalyptic Event Logger\n");
    printf("================================\n");

    do {
        printf("Enter Faction Name: ");
        fgets(faction, sizeof(faction), stdin);
        faction[strcspn(faction, "\n")] = 0; // Removing newline

        printf("Enter Event Description: ");
        fgets(event, sizeof(event), stdin);
        event[strcspn(event, "\n")] = 0; // Removing newline

        logEvent(faction, event);
        
        printf("Do you want to log another event? (y/n): ");
        continueLogging = getchar(); // Read the next character
        getchar(); // Consume the newline character left in the buffer
    } while (continueLogging == 'y' || continueLogging == 'Y');

    displayLog();

    // Save log to file
    FILE *file = fopen("event_log.txt", "w");
    if (file == NULL) {
        printf("Could not open file to save log.\n");
        return 1;
    }

    for (int i = 0; i < eventCount; i++) {
        fprintf(file, "[%s] [%s]: %s\n", eventLog[i].timestamp, eventLog[i].faction, eventLog[i].event);
    }

    fclose(file);
    printf("Event log saved to event_log.txt\n");
    
    return 0;
}