//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define LOG_FILE "system_events.log"
#define MAX_EVENTS 100

typedef enum {
    EVENT_LOGIN,
    EVENT_ERROR,
    EVENT_WARNING,
    EVENT_CUSTOM
} EventType;

typedef struct {
    EventType type;
    char message[256];
    time_t timestamp;
} SystemEvent;

SystemEvent eventLog[MAX_EVENTS];
int eventCount = 0;

void writeLog(SystemEvent *event) {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Failed to open log file");
        return;
    }
    
    char *eventTypeStr;
    switch (event->type) {
        case EVENT_LOGIN: eventTypeStr = "LOGIN"; break;
        case EVENT_ERROR: eventTypeStr = "ERROR"; break;
        case EVENT_WARNING: eventTypeStr = "WARNING"; break;
        case EVENT_CUSTOM: eventTypeStr = "CUSTOM"; break;
        default: eventTypeStr = "UNKNOWN"; break;
    }
    
    fprintf(file, "[%ld] %s: %s\n", event->timestamp, eventTypeStr, event->message);
    fclose(file);
}

void addEvent(EventType type, const char *message) {
    if (eventCount >= MAX_EVENTS) {
        printf("Event log is full!\n");
        return;
    }
    
    SystemEvent newEvent;
    newEvent.type = type;
    strncpy(newEvent.message, message, sizeof(newEvent.message) - 1);
    newEvent.message[sizeof(newEvent.message) - 1] = '\0';
    newEvent.timestamp = time(NULL);
    
    eventLog[eventCount++] = newEvent;
    writeLog(&newEvent);
}

void *monitorUserActivity(void *arg) {
    char userAction[256];

    while (1) {
        printf("Enter a user action (type 'exit' to stop): ");
        fgets(userAction, sizeof(userAction), stdin);
        
        userAction[strcspn(userAction, "\n")] = '\0'; // Remove newline character
        
        if (strcmp(userAction, "exit") == 0) {
            break;
        }
        
        addEvent(EVENT_LOGIN, userAction);
    }
    
    return NULL;
}

void *simulateError() {
    sleep(5);
    addEvent(EVENT_ERROR, "Simulated error occurred.");
    return NULL;
}

void *simulateWarning() {
    sleep(10);
    addEvent(EVENT_WARNING, "Simulated warning: Check system performance.");
    return NULL;
}

int main() {
    pthread_t userActivityThread, errorThread, warningThread;
    
    // Create threads to monitor user activity, simulate error, and warning
    pthread_create(&userActivityThread, NULL, monitorUserActivity, NULL);
    pthread_create(&errorThread, NULL, simulateError, NULL);
    pthread_create(&warningThread, NULL, simulateWarning, NULL);
    
    // Wait for the threads to complete
    pthread_join(userActivityThread, NULL);
    pthread_join(errorThread, NULL);
    pthread_join(warningThread, NULL);
    
    printf("Event logging completed. Check %s for details.\n", LOG_FILE);
    return 0;
}