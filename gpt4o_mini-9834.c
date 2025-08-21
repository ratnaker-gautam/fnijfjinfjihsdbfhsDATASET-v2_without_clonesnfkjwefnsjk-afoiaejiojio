//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LEN 256

typedef struct {
    time_t timestamp;
    char event[MAX_EVENT_LEN];
} SecurityEvent;

SecurityEvent eventLog[MAX_EVENTS];
int eventCount = 0;

void logEvent(const char *eventDescription) {
    if (eventCount < MAX_EVENTS) {
        eventLog[eventCount].timestamp = time(NULL);
        strncpy(eventLog[eventCount].event, eventDescription, MAX_EVENT_LEN);
        eventCount++;
    } else {
        printf("Event log is full; cannot log new events.\n");
    }
}

void printEvent(SecurityEvent event) {
    char timeString[26];
    struct tm* tm_info;
    
    tm_info = localtime(&event.timestamp);
    strftime(timeString, 26, "%Y-%m-%d %H:%M:%S", tm_info);
    
    printf("[%s] Event: %s\n", timeString, event.event);
}

void printEventLog() {
    printf("=== Security Event Log ===\n");
    for (int i = 0; i < eventCount; i++) {
        printEvent(eventLog[i]);
    }
}

void checkForIntrusion(const char *input) {
    if (strstr(input, "unauthorized") != NULL || 
        strstr(input, "breach") != NULL || 
        strstr(input, "attack") != NULL) {
        logEvent("Intrusion detected: possible unauthorized access.");
        printf("Oh, dear heart, a shadow looms over our love!\n");
        printf("Did the stars not twinkle enough to warn us?\n");
    } else {
        logEvent("Normal access: all seems well.");
        printf("Fear not, my beloved; the evening is serene.\n");
    }
}

int main() {
    char userInput[MAX_EVENT_LEN];

    printf("Dear user, welcome to our love's sanctuary!\n");
    printf("Tell me, what transpires in your world today? (Type 'exit' to leave)\n");

    while (1) {
        printf("Input: ");
        fgets(userInput, MAX_EVENT_LEN, stdin);
        
        // Remove newline character
        userInput[strcspn(userInput, "\n")] = 0;
        
        if (strcmp(userInput, "exit") == 0) {
            break;
        }
        
        checkForIntrusion(userInput);
        printf("\n");
    }

    printEventLog();
    printf("Farewell, until we meet again, dear heart.\n");
    return 0;
}