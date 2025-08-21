//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define IP_LENGTH 16
#define DESCRIPTION_LENGTH 256

typedef struct {
    char ip[IP_LENGTH];
    char description[DESCRIPTION_LENGTH];
    time_t timestamp;
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logIndex = 0;

void addLogEntry(const char *ip, const char *description) {
    if (logIndex < MAX_LOG_ENTRIES) {
        strncpy(logEntries[logIndex].ip, ip, IP_LENGTH - 1);
        logEntries[logIndex].ip[IP_LENGTH - 1] = '\0';  // Ensure null termination
        strncpy(logEntries[logIndex].description, description, DESCRIPTION_LENGTH - 1);
        logEntries[logIndex].description[DESCRIPTION_LENGTH - 1] = '\0';  // Ensure null termination
        logEntries[logIndex].timestamp = time(NULL);
        logIndex++;
    } else {
        printf("Log is full, cannot add more entries.\n");
    }
}

void printLogEntries() {
    printf("\n--- Intrusion Log ---\n");
    for (int i = 0; i < logIndex; i++) {
        printf("IP: %s\n", logEntries[i].ip);
        printf("Description: %s\n", logEntries[i].description);
        printf("Timestamp: %s",
               ctime(&(logEntries[i].timestamp))); // Convert to readable format
    }
}

void detectIntrusion(const char *incomingIP) {
    // Simulated detection method for unusual activity
    if (strcmp(incomingIP, "192.168.1.100") == 0) {
        addLogEntry(incomingIP, "Unusual login attempt detected.");
    } else if (strcmp(incomingIP, "123.456.789.000") == 0) {
        addLogEntry(incomingIP, "Brute-force attack detected.");
    } else {
        printf("No intrusion detected from IP: %s\n", incomingIP);
    }
}

int main() {
    char incomingIP[IP_LENGTH];
    
    while (1) {
        printf("\nEnter incoming IP address (or type 'exit' to quit): ");
        scanf("%15s", incomingIP);
        
        if (strcmp(incomingIP, "exit") == 0) {
            break;
        }
        
        detectIntrusion(incomingIP);
        printLogEntries();
    }

    printf("Exiting the Intrusion Detection System.\n");
    return 0;
}