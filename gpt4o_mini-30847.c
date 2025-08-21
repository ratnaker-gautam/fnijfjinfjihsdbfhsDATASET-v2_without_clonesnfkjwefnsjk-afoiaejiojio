//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_EVENTS 100
#define BUFFER_SIZE 256

typedef struct {
    char eventType[50];
    char timestamp[20];
} Event;

Event eventLog[MAX_EVENTS];
int eventCount = 0;

void logEvent(const char *eventType) {
    if (eventCount < MAX_EVENTS) {
        strcpy(eventLog[eventCount].eventType, eventType);
        time_t now = time(NULL);
        strftime(eventLog[eventCount].timestamp, sizeof(eventLog[eventCount].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
        eventCount++;
        printf("Logged Event: %s at %s\n", eventType, eventLog[eventCount - 1].timestamp);
    } else {
        printf("Event log is full!\n");
    }
}

void printEventLog() {
    printf("\n--- Event Log ---\n");
    for (int i = 0; i < eventCount; i++) {
        printf("Event: %s, Timestamp: %s\n", eventLog[i].eventType, eventLog[i].timestamp);
    }
    printf("------------------\n");
}

void detectIntrusion(const char *input) {
    if (strstr(input, "unauthorized_access") != NULL) {
        logEvent("Intrusion Detected: Unauthorized Access Attempt");
    } else if (strstr(input, "malware_activity") != NULL) {
        logEvent("Intrusion Detected: Malware Activity");
    } else {
        printf("No threats detected!\n");
    }
}

void simulateInput() {
    char *inputs[] = {
        "user_login_success",
        "unauthorized_access",
        "file_download",
        "malware_activity",
        "user_logout",
        "system_backup"
    };
    int randomIndex = rand() % 6; // Randomly select an input
    detectIntrusion(inputs[randomIndex]);
}

int main() {
    srand(time(0));  // Seed the random number generator
    printf("Welcome to the Happy Intrusion Detection System!\n");

    for (int i = 0; i < 10; i++) {  // Simulate 10 input events
        printf("\nSimulating event...\n");
        simulateInput();
        sleep(1); // Sleep for a second to show the simulation is ongoing
    }

    printEventLog();
    printf("Thank you for using the Happy Intrusion Detection System! Stay safe!\n");
    
    return 0;
}