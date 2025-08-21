//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256
#define MAX_LOG_ENTRIES 100

typedef struct {
    time_t timestamp;
    char event[MAX_EVENT_LENGTH];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int entryCount = 0;

void logEvent(const char *event) {
    if (entryCount < MAX_LOG_ENTRIES) {
        time(&logEntries[entryCount].timestamp);
        strncpy(logEntries[entryCount].event, event, MAX_EVENT_LENGTH - 1);
        logEntries[entryCount].event[MAX_EVENT_LENGTH - 1] = '\0'; // Ensure null termination
        entryCount++;
    } else {
        printf("Log is full, unable to log more events.\n");
    }
}

void writeLogToFile() {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }
    
    for (int i = 0; i < entryCount; i++) {
        char timeBuffer[26];
        struct tm* tm_info = localtime(&logEntries[i].timestamp);
        strftime(timeBuffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(file, "[%s] %s\n", timeBuffer, logEntries[i].event);
    }

    fclose(file);
    entryCount = 0; // Reset entry count after writing to file
}

void mysticalCreatureObservation() {
    logEvent("The mystical creature awoke from its slumber.");
    logEvent("The creature senses a human's presence.");
    logEvent("It observes the clicking of keys...");
    logEvent("Scribbling down the events of the realm.");
}

int main() {
    mysticalCreatureObservation();
    
    // Simulating some system events
    logEvent("A process started: creature.run()");
    sleep(1); // Sleep for demonstration
    logEvent("A process ended: creature.run()");
    
    logEvent("A mysterious network activity detected.");
    sleep(1);
    logEvent("The creature delves deeper into the woods.");  
    sleep(2);
    logEvent("The creature pondered over its existence.");

    writeLogToFile();
    
    printf("The mystical creature has documented today's events.\n");
    return 0;
}