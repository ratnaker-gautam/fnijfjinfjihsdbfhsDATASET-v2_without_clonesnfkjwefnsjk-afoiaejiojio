//Falcon-180B DATASET v1.0 Category: System event logger ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 64

// Struct to hold event data
typedef struct {
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

int main() {
    FILE *logFile;
    char logFileName[64] = "event_log.txt";
    Event events[MAX_EVENTS];
    int numEvents = 0;
    
    // Open log file for appending
    logFile = fopen(logFileName, "a");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    // Main loop
    while (1) {
        // Prompt user for input
        printf("Enter an event (or type 'quit' to exit): ");
        fgets(events[numEvents].message, EVENT_SIZE, stdin);
        
        // Check if user wants to quit
        if (strcmp(events[numEvents].message, "quit") == 0) {
            break;
        }
        
        // Get current timestamp
        time_t now = time(NULL);
        events[numEvents].timestamp = now;
        
        // Increment number of events
        numEvents++;
        
        // Write event to log file
        fprintf(logFile, "%s - %ld\n", events[numEvents-1].message, events[numEvents-1].timestamp);
        
        // Clear input buffer
        memset(events[numEvents-1].message, 0, EVENT_SIZE);
    }

    // Close log file
    fclose(logFile);
    
    return 0;
}